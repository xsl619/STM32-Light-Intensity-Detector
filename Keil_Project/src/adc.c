/******************************************************************************
 * 文件名: adc.c
 * 描述: ADC驱动实现 - 采集电位器模拟光照信号，含数字滤波
 * 硬件平台: STM32F103C8
 * 连接: 电位器中间抽头 -> PA0 (ADC1通道0)
 ******************************************************************************/
#include "adc.h"

/**
 * @brief  初始化ADC1
 * @note   配置PA0为模拟输入
 *         ADC1通道0，12位分辨率
 *         使用软件触发，连续转换模式
 *         ADC时钟配置为12MHz (72MHz / 6)
 */
void ADC_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef ADC_InitStructure;
    
    /* 1. 使能GPIOA和ADC1时钟 */
    RCC_APB2PeriphClockCmd(ADC_GPIO_CLK | ADC_CLK, ENABLE);
    
    /* 2. 配置PA0为模拟输入 */
    GPIO_InitStructure.GPIO_Pin = ADC_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;  /* 模拟输入 */
    GPIO_Init(ADC_GPIO_PORT, &GPIO_InitStructure);
    
    /* 3. 复位ADC1 */
    ADC_DeInit(ADCx);
    
    /* 4. 配置ADC1 */
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;              /* 独立模式 */
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;                   /* 单通道模式 */
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;             /* 单次转换 */
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;  /* 软件触发 */
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;          /* 右对齐 */
    ADC_InitStructure.ADC_NbrOfChannel = 1;                         /* 1个通道 */
    ADC_Init(ADCx, &ADC_InitStructure);
    
    /* 5. 配置ADC时钟分频 (72MHz / 6 = 12MHz) */
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);
    
    /* 6. 配置ADC通道: 采样时间55.5周期 */
    ADC_RegularChannelConfig(ADCx, ADC_CHANNEL, 1, ADC_SampleTime_55Cycles5);
    
    /* 7. 使能ADC */
    ADC_Cmd(ADCx, ENABLE);
    
    /* 8. 复位校准 */
    ADC_ResetCalibration(ADCx);
    while (ADC_GetResetCalibrationStatus(ADCx));
    
    /* 9. 开始校准 */
    ADC_StartCalibration(ADCx);
    while (ADC_GetCalibrationStatus(ADCx));
}

/**
 * @brief  获取单次ADC转换值
 * @retval 12位ADC值 (0~4095)
 */
uint16_t ADC_GetValue(void)
{
    /* 软件触发ADC转换 */
    ADC_SoftwareStartConvCmd(ADCx, ENABLE);
    
    /* 等待转换完成 */
    while (!ADC_GetFlagStatus(ADCx, ADC_FLAG_EOC));
    
    /* 返回转换结果 */
    return ADC_GetConversionValue(ADCx);
}

/**
 * @brief  获取经过均值滤波后的ADC值
 * @note   连续采样ADC_SAMPLE_COUNT次，取算术平均值
 * @retval 滤波后的ADC值 (0~4095)
 */
uint16_t ADC_GetFilteredValue(void)
{
    uint32_t sum = 0;
    uint8_t i;
    
    for (i = 0; i < ADC_SAMPLE_COUNT; i++)
    {
        sum += ADC_GetValue();
    }
    
    return (uint16_t)(sum / ADC_SAMPLE_COUNT);
}

/**
 * @brief  获取ADC通道电压值
 * @retval 电压值 (单位: V)
 */
float ADC_GetVoltage(void)
{
    uint16_t adc_val = ADC_GetFilteredValue();
    return (float)adc_val * ADC_REF_VOLTAGE / ADC_RESOLUTION;
}

/**
 * @brief  获取光照百分比
 * @note   将ADC值映射为0~100%光照强度
 *         ADC=0 -> 0% (完全黑暗)
 *         ADC=4095 -> 100% (最亮)
 * @retval 光照百分比 (0~100)
 */
uint8_t ADC_GetLightPercent(void)
{
    uint16_t adc_val = ADC_GetFilteredValue();
    float percent = (float)adc_val * 100.0f / ADC_RESOLUTION;
    
    /* 四舍五入取整 */
    return (uint8_t)(percent + 0.5f);
}
