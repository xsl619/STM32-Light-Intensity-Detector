/******************************************************************************
 * 文件名: delay.c
 * 描述: 基于SysTick的精确延时函数
 * 硬件平台: STM32F103C8 (72MHz)
 ******************************************************************************/
#include "delay.h"

static uint32_t g_fac_us = 0;  // us延时倍乘数

/**
 * @brief  初始化延时函数
 * @note   使用SysTick定时器实现精确延时
 *         系统时钟72MHz，SysTick时钟为72MHz/8 = 9MHz (HCLK/8)
 */
void Delay_Init(void)
{
    /* 配置SysTick时钟源为HCLK/8 */
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
    
    /* 72MHz / 8 = 9MHz, 即1us计数9次 */
    g_fac_us = SystemCoreClock / 8000000;
}

/**
 * @brief  微秒级延时
 * @param  us: 延时微秒数 (0~233015)
 */
void Delay_us(uint32_t us)
{
    uint32_t temp = 0;
    
    /* 设置重装载值 */
    SysTick->LOAD = us * g_fac_us;
    
    /* 清空计数器，写入当前值寄存器会清空COUNTFLAG标志 */
    SysTick->VAL = 0;
    
    /* 启动SysTick定时器 */
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
    
    /* 等待计数完成 */
    do
    {
        temp = SysTick->CTRL;
    } while ((temp & 0x01) && !(temp & (1 << 16)));  /* 等待COUNTFLAG置位 */
    
    /* 关闭SysTick定时器 */
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    
    /* 清空计数器 */
    SysTick->VAL = 0;
}

/**
 * @brief  毫秒级延时
 * @param  ms: 延时毫秒数 (0~233015)
 */
void Delay_ms(uint32_t ms)
{
    uint32_t i;
    
    for (i = 0; i < ms; i++)
    {
        Delay_us(1000);
    }
}
