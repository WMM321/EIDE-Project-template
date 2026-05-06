#include "key.h"

//=============================================================================
// 私有变量 (volatile: 被 ISR 修改，必须防止编译器优化)
//=============================================================================

// 按键状态机
static volatile KEY_State_t key_state = KEY_STATE_IDLE;
static volatile u8 key_debounce_counter = 0;     // 消抖计数器
static volatile u8 key_current_value = KEY_NONE; // 当前按键值
static volatile u8 key_pressed_event = KEY_NONE; // 按键按下事件 (边沿触发)
static volatile u8 key_raw_input = KEY_NONE;     // 原始输入值

//=============================================================================
// 基础函数
//=============================================================================

/**
 * @brief  初始化按键
 */
void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能 GPIOA、GPIOB 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB, ENABLE);

    // 配置 PA5(KEY1)、PA4(KEY2)、PA0(KEY3) 为上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置 PB9(KEY4) 为上拉输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 初始化状态机
    key_state = KEY_STATE_IDLE;
    key_debounce_counter = 0;
    key_current_value = KEY_NONE;
    key_pressed_event = KEY_NONE;
}

//=============================================================================
// 阻塞接口（兼容旧代码）
//=============================================================================

/**
 * @brief  按键扫描（阻塞式，兼容旧代码）
 * @param  mode: 0=不支持连续按, 1=支持连续按
 * @return 按键值
 */
u8 KEY_Scan(u8 mode)
{
    static u8 key_up = 1;

    if (mode) key_up = 1;

    if (key_up && (KEY1_READ() == 0 || KEY2_READ() == 0 || KEY3_READ() == 0 || KEY4_READ() == 0))
    {
        delay_ms(10);
        key_up = 0;
        if (KEY1_READ() == 0) return KEY1_PRESS;
        if (KEY2_READ() == 0) return KEY2_PRESS;
        if (KEY3_READ() == 0) return KEY3_PRESS;
        if (KEY4_READ() == 0) return KEY4_PRESS;
    }
    else if (KEY1_READ() == 1 && KEY2_READ() == 1 && KEY3_READ() == 1 && KEY4_READ() == 1)
    {
        key_up = 1;
    }

    return KEY_NONE;
}

//=============================================================================
// 非阻塞接口实现
//=============================================================================

/**
 * @brief  读取原始按键输入
 * @return 按键位掩码
 */
static u8 KEY_ReadRaw(void)
{
    u8 value = KEY_NONE;

    if (KEY1_READ() == 0) value |= KEY1_PRESS;
    if (KEY2_READ() == 0) value |= KEY2_PRESS;
    if (KEY3_READ() == 0) value |= KEY3_PRESS;
    if (KEY4_READ() == 0) value |= KEY4_PRESS;

    return value;
}

/**
 * @brief  状态更新 (在 SysTick_Handler 中调用, 1ms 周期)
 */
void KEY_Update(void)
{
    key_raw_input = KEY_ReadRaw();

    switch (key_state)
    {
    case KEY_STATE_IDLE:
        if (key_raw_input != KEY_NONE)
        {
            // 检测到按键按下，进入消抖
            key_state = KEY_STATE_DEBOUNCE_PRESS;
            key_debounce_counter = 0;
        }
        break;

    case KEY_STATE_DEBOUNCE_PRESS:
        key_debounce_counter++;

        if (key_debounce_counter >= KEY_DEBOUNCE_MS)
        {
            // 消抖完成，确认按键状态
            if (key_raw_input != KEY_NONE)
            {
                key_current_value = key_raw_input;
                key_pressed_event = key_raw_input;  // 触发按下事件
                key_state = KEY_STATE_PRESSED;
            }
            else
            {
                // 抖动，返回空闲
                key_state = KEY_STATE_IDLE;
            }
            key_debounce_counter = 0;
        }
        break;

    case KEY_STATE_PRESSED:
        if (key_raw_input == KEY_NONE)
        {
            // 检测到释放，进入释放消抖
            key_state = KEY_STATE_DEBOUNCE_RELEASE;
            key_debounce_counter = 0;
        }
        else
        {
            // 更新当前按键值（支持多键）
            key_current_value = key_raw_input;
        }
        break;

    case KEY_STATE_DEBOUNCE_RELEASE:
        key_debounce_counter++;

        if (key_debounce_counter >= KEY_DEBOUNCE_MS)
        {
            if (key_raw_input == KEY_NONE)
            {
                // 确认释放
                key_current_value = KEY_NONE;
                key_state = KEY_STATE_IDLE;
            }
            else
            {
                // 抖动，返回按下状态
                key_state = KEY_STATE_PRESSED;
            }
            key_debounce_counter = 0;
        }
        break;

    default:
        key_state = KEY_STATE_IDLE;
        break;
    }
}

/**
 * @brief  获取当前按键状态
 * @return 按键位掩码
 */
u8 KEY_GetState(void)
{
    return key_current_value;
}

/**
 * @brief  获取按键按下事件 (边沿触发，读取后自动清除)
 * @return 按键位掩码
 * @note   使用临界区保护，防止 ISR 竞态
 */
u8 KEY_GetPressed(void)
{
    u8 event;
    __disable_irq();
    event = key_pressed_event;
    key_pressed_event = KEY_NONE;
    __enable_irq();
    return event;
}

/**
 * @brief  检查是否有按键按下
 * @return 1=有按键按下, 0=无
 */
u8 KEY_IsAnyPressed(void)
{
    return (key_current_value != KEY_NONE) ? 1 : 0;
}

/**
 * @brief  清除按键事件
 * @note   使用临界区保护，防止 ISR 竞态
 */
void KEY_ClearEvent(void)
{
    __disable_irq();
    key_pressed_event = KEY_NONE;
    __enable_irq();
}

//=============================================================================
// 测试接口
//=============================================================================

/**
 * @brief  按键测试函数
 * @note   在主循环中调用，通过串口输出测试结果
 */
void KEY_Test(void)
{
    static u8 last_state = KEY_NONE;
    static u32 test_counter = 0;
    u8 current = KEY_GetState();

    // 检测状态变化
    if (current != last_state)
    {
        test_counter++;
        printf("\r\n[KEY Test #%d] State: 0x%02X", test_counter, current);

        if (current & KEY1_PRESS) printf(" KEY1");
        if (current & KEY2_PRESS) printf(" KEY2");
        if (current & KEY3_PRESS) printf(" KEY3");
        if (current & KEY4_PRESS) printf(" KEY4");
        if (current == KEY_NONE) printf(" (released)");

        last_state = current;
    }

    // 检测按下事件
    u8 event = KEY_GetPressed();
    if (event != KEY_NONE)
    {
        printf("\r\n[KEY Event] Pressed: 0x%02X", event);
    }
}
