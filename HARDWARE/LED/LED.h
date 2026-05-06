#ifndef __LED_H
#define __LED_H
#include "sys.h"

// LED 引脚定义（低电平点亮）
#define LED0 PCout(13)  // LED0 - PC13 (默认引脚)
#define LED1 PBout(3)   // LED1 - PB3  (D1)
#define LED2 PAout(15)  // LED2 - PA15 (D2)
#define LED3 PAout(12)  // LED3 - PA12 (D3)
#define LED4 PAout(11)  // LED4 - PA11 (D4)

void LED_Init(void);

void LED0_On(void);
void LED0_Off(void);
void LED0_Toggle(void);

void LED1_On(void);
void LED1_Off(void);
void LED1_Toggle(void);

void LED2_On(void);
void LED2_Off(void);
void LED2_Toggle(void);

void LED3_On(void);
void LED3_Off(void);
void LED3_Toggle(void);

void LED4_On(void);
void LED4_Off(void);
void LED4_Toggle(void);

#endif
