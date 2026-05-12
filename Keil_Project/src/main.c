/******************************************************************************
 * 文件名: main.c
 * 描述: 基于STM32的简易光照强度检测仪 - 主程序
 *       功能: 通过电位器模拟光照信号，ADC采集后显示在OLED上，
 *             同时LED闪烁频率随光照强度变化
 * 硬件平台: STM32F103C8 (Proteus仿真)
 * 连接:
 *   PA0 - 电位器中间抽头 (ADC1通道0)
 *   PB0 - LED (通过220Ω限流电阻)
 *   PB6 - OLED SCL (I2C1)
 *   PB7 - OLED SDA (I2C1)
 ******************************************************************************/
#include "stm32f10x.h"
#include "delay.h"
#include "adc.h"
#include "led.h"
#include "oled.h"

/* 光照状态文字 */
static const char* GetLightStatus(uint8_t percent)
{
    if (percent <= 20)   return "Dark";
    if (percent <= 40)   return "Dim";
    if (percent <= 60)   return "Normal";
    if (percent <= 80)   return "Bright";
    return "Very Bright";
}

/**
 * @brief  主函数
 */
int main(void)
{
    uint8_t light_percent = 0;
    uint16_t blink_delay = 0;
    uint8_t last_percent = 0xFF;  /* 初始化为不同值，确保首次刷新 */
    
    /* 系统初始化 */
    Delay_Init();
    LED_Init();
    ADC_Init();
    OLED_Init();
    
    /* 显示开机画面 */
    OLED_Clear();
    OLED_ShowString(20, 0, "Light Detector", FONT_8x16);
    OLED_ShowString(20, 20, "STM32F103C8", FONT_6x8);
    OLED_ShowString(10, 30, "Initializing...", FONT_6x8);
    OLED_Display();
    Delay_ms(1000);
    
    /* 主循环 */
    while (1)
    {
        /* 1. 采集光照数据 (含数字滤波) */
        light_percent = ADC_GetLightPercent();
        
        /* 2. 如果光照值变化，更新OLED显示 */
        if (light_percent != last_percent)
        {
            OLED_Clear();
            
            /* 第1行: 标题 */
            OLED_ShowString(0, 0, "Light Detector", FONT_6x8);
            
            /* 第2行: 光照百分比 (大字显示) */
            OLED_ShowString(0, 12, "Light:", FONT_8x16);
            OLED_ShowNum(72, 12, light_percent, 3, FONT_8x16);
            OLED_ShowString(104, 12, "%", FONT_8x16);
            
            /* 第3行: 进度条 */
            OLED_DrawProgressBar(0, 32, 128, 10, light_percent);
            
            /* 第4行: 状态文字 */
            OLED_ShowString(0, 48, "Status: ", FONT_6x8);
            OLED_ShowString(48, 48, GetLightStatus(light_percent), FONT_6x8);
            
            /* 第5行: ADC原始值 (调试信息) */
            /* OLED_ShowString(0, 56, "ADC:", FONT_6x8); */
            /* OLED_ShowNum(30, 56, ADC_GetFilteredValue(), 4, FONT_6x8); */
            
            /* 刷新显示 */
            OLED_Display();
            
            last_percent = light_percent;
        }
        
        /* 3. 根据光照强度控制LED闪烁 */
        blink_delay = LED_GetBlinkDelay(light_percent);
        LED_TOGGLE();
        Delay_ms(blink_delay);
    }
}
