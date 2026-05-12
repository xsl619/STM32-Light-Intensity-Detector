/******************************************************************************
 * 文件名: led.h
 * 描述: LED驱动头文件
 * 硬件平台: STM32F103C8
 * 连接: LED -> PB0 (通过220Ω限流电阻)
 ******************************************************************************/
#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

/* LED引脚定义: PB0 */
#define LED_GPIO_PORT        GPIOB
#define LED_GPIO_PIN         GPIO_Pin_0
#define LED_GPIO_CLK         RCC_APB2Periph_GPIOB

/* LED控制宏 */
#define LED_ON()             GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN)   /* 低电平点亮 */
#define LED_OFF()            GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN)     /* 高电平熄灭 */
#define LED_TOGGLE()         (LED_GPIO_PORT->ODR ^= LED_GPIO_PIN)          /* 翻转电平 */

/* 光照强度等级 */
typedef enum {
    LIGHT_LEVEL_DARK    = 0,    /* 黑暗: 0~20% */
    LIGHT_LEVEL_DIM     = 1,    /* 较暗: 20~40% */
    LIGHT_LEVEL_NORMAL  = 2,    /* 正常: 40~60% */
    LIGHT_LEVEL_BRIGHT  = 3,    /* 较亮: 60~80% */
    LIGHT_LEVEL_VERY_BRIGHT = 4 /* 极亮: 80~100% */
} LightLevel_t;

void LED_Init(void);
void LED_SetBlinkSpeed(uint8_t light_percent);
uint16_t LED_GetBlinkDelay(uint8_t light_percent);

#endif /* __LED_H */
