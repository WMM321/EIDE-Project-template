#include "sys.h"
#include "delay.h"
#include "LED/LED.h"
#include "KEY/KEY.h"

void System_Init(void)
{
    // 时钟初始化 (72MHz)
    Stm32_Clock_Init(9);

    // JTAG 配置 (SWD 调试模式)
    JTAG_Set(JTAG_SWD_DISABLE);
    JTAG_Set(SWD_ENABLE);

    // SysTick 延时初始化
    delay_init();

    // 硬件驱动初始化
    LED_Init();
    KEY_Init();

    // USART1 初始化 (115200bps, 支持 printf)
    uart_init(115200);
}

int main(void)
{
    System_Init();

    printf("\r\n========================================");
    printf("\r\n  STM32F103C8T6 EIDE Project Template");
    printf("\r\n  Version: 1.0");
    printf("\r\n  Clock: 72MHz");
    printf("\r\n  USART1: 115200bps");
    printf("\r\n========================================\r\n");

    while (1)
    {
        // 获取按键事件
        u8 key_event = KEY_GetPressed();

        // 按键按下时切换 LED1 并打印信息
        if (key_event) {
            LED1_Toggle();

            printf("[KEY] Pressed: 0x%02X", key_event);
            if (key_event & KEY1_PRESS) printf(" (KEY1)");
            if (key_event & KEY2_PRESS) printf(" (KEY2)");
            if (key_event & KEY3_PRESS) printf(" (KEY3)");
            if (key_event & KEY4_PRESS) printf(" (KEY4)");
            printf("\r\n");
        }

        // LED 指示灯闪烁 (每 1 秒)
        static u8 led_counter = 0;
        if (++led_counter >= 30) {
            led_counter = 0;
            LED0_Toggle();
        }

        delay_ms(33);
    }
}
