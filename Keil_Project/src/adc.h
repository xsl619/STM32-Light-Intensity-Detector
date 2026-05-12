/******************************************************************************
 * 文件名: adc.h
 * 描述: ADC驱动头文件 - 采集电位器模拟光照信号
 * 硬件平台: STM32F103C8
 * 连接: 电位器中间抽头 -> PA0 (ADC1通道0)
 ******************************************************************************/
#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"

/* ADC引脚定义 */
#define ADC_GPIO_PORT        GPIOA
#define ADC_GPIO_PIN         GPIO_Pin_0
#define ADC_GPIO_CLK         RCC_APB2Periph_GPIOA

/* ADC通道定义 */
#define ADCx                 ADC1
#define ADC_CHANNEL          ADC_Channel_0
#define ADC_CLK              RCC_APB2Periph_ADC1

/* ADC采样次数 (用于均值滤波) */
#define ADC_SAMPLE_COUNT     10

/* ADC参考电压 */
#define ADC_REF_VOLTAGE      3.3f
#define ADC_RESOLUTION       4095.0f  /* 12位ADC */

void ADC_Init(void);
uint16_t ADC_GetValue(void);
uint16_t ADC_GetFilteredValue(void);
float ADC_GetVoltage(void);
uint8_t ADC_GetLightPercent(void);

#endif /* __ADC_H */
