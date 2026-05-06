#include "led.h"

void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能 GPIOC 时钟 (LED0: PC13)
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    // 使能 GPIOA 时钟 (LED2: PA15, LED3: PA12, LED4: PA11)
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15 | GPIO_Pin_12 | GPIO_Pin_11;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 使能 GPIOB 时钟 (LED1: PB3)
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 初始状态：LED 灭（高电平）
    LED0 = 1;
    LED1 = 1;
    LED2 = 1;
    LED3 = 1;
    LED4 = 1;
}

// LED0 - PC13
void LED0_On(void)   { LED0 = 0; }
void LED0_Off(void)  { LED0 = 1; }
void LED0_Toggle(void) { LED0 = !LED0; }

// LED1 - PB3
void LED1_On(void)   { LED1 = 0; }
void LED1_Off(void)  { LED1 = 1; }
void LED1_Toggle(void) { LED1 = !LED1; }

// LED2 - PA15
void LED2_On(void)   { LED2 = 0; }
void LED2_Off(void)  { LED2 = 1; }
void LED2_Toggle(void) { LED2 = !LED2; }

// LED3 - PA12
void LED3_On(void)   { LED3 = 0; }
void LED3_Off(void)  { LED3 = 1; }
void LED3_Toggle(void) { LED3 = !LED3; }

// LED4 - PA11
void LED4_On(void)   { LED4 = 0; }
void LED4_Off(void)  { LED4 = 1; }
void LED4_Toggle(void) { LED4 = !LED4; }
