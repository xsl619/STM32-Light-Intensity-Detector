/******************************************************************************
 * 文件名: led.c
 * 描述: LED驱动实现 - 光照强度越强，LED闪烁越快
 * 硬件平台: STM32F103C8
 * 连接: LED -> PB0 (通过220Ω限流电阻)
 ******************************************************************************/
#include "led.h"

/**
 * @brief  初始化LED引脚
 * @note   PB0配置为推挽输出，初始状态为熄灭
 */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    /* 使能GPIOB时钟 */
    RCC_APB2PeriphClockCmd(LED_GPIO_CLK, ENABLE);
    
    /* 配置PB0为推挽输出，50MHz */
    GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
    
    /* 初始状态: LED熄灭 */
    LED_OFF();
}

/**
 * @brief  根据光照百分比获取LED闪烁延时
 * @param  light_percent: 光照百分比 (0~100)
 * @retval 闪烁延时值 (ms)
 * @note   光照越强，延时越短，闪烁越快
 *         0~20%:   1000ms (慢速闪烁)
 *         20~40%:  600ms
 *         40~60%:  300ms
 *         60~80%:  150ms
 *         80~100%: 80ms  (快速闪烁)
 */
uint16_t LED_GetBlinkDelay(uint8_t light_percent)
{
    uint16_t delay;
    
    if (light_percent <= 20)
    {
        delay = 1000;  /* 黑暗 - 慢速闪烁 */
    }
    else if (light_percent <= 40)
    {
        delay = 600;   /* 较暗 */
    }
    else if (light_percent <= 60)
    {
        delay = 300;   /* 正常 */
    }
    else if (light_percent <= 80)
    {
        delay = 150;   /* 较亮 */
    }
    else
    {
        delay = 80;    /* 极亮 - 快速闪烁 */
    }
    
    return delay;
}

/**
 * @brief  根据光照百分比设置LED闪烁速度
 * @param  light_percent: 光照百分比 (0~100)
 * @note   此函数仅返回延时值，由主循环控制闪烁
 *         实际闪烁控制在主程序的while循环中实现
 */
void LED_SetBlinkSpeed(uint8_t light_percent)
{
    /* 闪烁控制由主循环调用LED_GetBlinkDelay()实现 */
    /* 此函数保留用于扩展，如PWM调光等 */
}
