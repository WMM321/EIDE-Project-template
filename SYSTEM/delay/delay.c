#include "delay.h"

//////////////////////////////////////////////////////////////////////////////////
// 本文件修改为支持后台任务（蜂鸣器等）的 SysTick 中断
// SYSTEM_SUPPORT_OS = 0 时，配置 SysTick 为 1ms 周期中断
// 延时函数使用查询方式，不修改 SysTick 配置
//////////////////////////////////////////////////////////////////////////////////

#if SYSTEM_SUPPORT_OS
#include "includes.h"
#endif

static u8  fac_us = 0;     // us 延时倍数
static u16 fac_ms = 0;     // ms 延时倍数


#if SYSTEM_SUPPORT_OS
// OS 支持代码（保留原有实现）

void delay_osschedlock(void)
{
#ifdef CPU_CFG_CRITICAL_METHOD
    OS_ERR err;
    OSSchedLock(&err);
#else
    OSSchedLock();
#endif
}

void delay_osschedunlock(void)
{
#ifdef CPU_CFG_CRITICAL_METHOD
    OS_ERR err;
    OSSchedUnlock(&err);
#else
    OSSchedUnlock();
#endif
}

void delay_ostimedly(u32 ticks)
{
#ifdef CPU_CFG_CRITICAL_METHOD
    OS_ERR err;
    OSTimeDly(ticks, OS_OPT_TIME_PERIODIC, &err);
#else
    OSTimeDly(ticks);
#endif
}

// OS 模式下的 SysTick_Handler 在此定义
void SysTick_Handler(void)
{
    if (delay_osrunning == 1) {
        OSIntEnter();
        OSTimeTick();
        OSIntExit();
    }
}

#endif


// 初始化延时函数
void delay_init(void)
{
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
    fac_us = SystemCoreClock / 8000000;

#if SYSTEM_SUPPORT_OS
    // OS 模式
    u32 reload;
    reload = SystemCoreClock / 8000000;
    reload *= 1000000 / delay_ostickspersec;
    fac_ms = 1000 / delay_ostickspersec;

    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
    SysTick->LOAD = reload;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;

#else
    // 非 OS 模式：配置 SysTick 为 1ms 周期中断
    fac_ms = (u16)fac_us * 1000;

    // 配置 SysTick 为 1ms 中断（用于蜂鸣器等后台任务）
    SysTick->LOAD = (u32)fac_ms - 1;            // 1ms 重载值
    SysTick->VAL = 0;                           // 清空当前值
    SysTick->CTRL = SysTick_CTRL_TICKINT_Msk |  // 启用中断
                   SysTick_CTRL_ENABLE_Msk;     // 启动 SysTick
#endif
}


#if SYSTEM_SUPPORT_OS
// OS 模式下的延时函数
void delay_us(u32 nus)
{
    u32 ticks;
    u32 told, tnow, tcnt = 0;
    u32 reload = SysTick->LOAD;
    ticks = nus * fac_us;
    tcnt = 0;
    delay_osschedlock();
    told = SysTick->VAL;
    while (1) {
        tnow = SysTick->VAL;
        if (tnow != told) {
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += reload - tnow + told;
            told = tnow;
            if (tcnt >= ticks) break;
        }
    };
    delay_osschedunlock();
}

void delay_ms(u16 nms)
{
    if (delay_osrunning && delay_osintnesting == 0) {
        if (nms >= fac_ms) {
            delay_ostimedly(nms / fac_ms);
        }
        nms %= fac_ms;
    }
    delay_us((u32)(nms * 1000));
}

#else
// 非 OS 模式下的延时函数（查询方式，不修改 SysTick 配置）
void delay_us(u32 nus)
{
    u32 told, tnow, tcnt = 0;
    u32 reload = SysTick->LOAD;
    u32 ticks = nus * fac_us;

    told = SysTick->VAL;
    while (1) {
        tnow = SysTick->VAL;
        if (tnow != told) {
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += reload - tnow + told;
            told = tnow;
            if (tcnt >= ticks) break;
        }
    }
}

void delay_ms(u16 nms)
{
    u32 i;
    for (i = 0; i < nms; i++) {
        delay_us(1000);
    }
}
#endif
