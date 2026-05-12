/******************************************************************************
 * 文件名: oled.h
 * 描述: OLED驱动头文件 - 0.96寸 SSD1306 128x64 I2C接口
 * 硬件平台: STM32F103C8
 * 连接: SCL -> PB6 (I2C1_SCL)
 *       SDA -> PB7 (I2C1_SDA)
 ******************************************************************************/
#ifndef __OLED_H
#define __OLED_H

#include "stm32f10x.h"

/* OLED尺寸定义 */
#define OLED_WIDTH          128
#define OLED_HEIGHT         64

/* I2C地址 (SSD1306 7位地址: 0x3C, 左移1位: 0x78) */
#define OLED_I2C_ADDR       0x78

/* I2C引脚定义 */
#define OLED_I2C             I2C1
#define OLED_I2C_CLK         RCC_APB1Periph_I2C1
#define OLED_GPIO_CLK        RCC_APB2Periph_GPIOB
#define OLED_SCL_PIN         GPIO_Pin_6
#define OLED_SDA_PIN         GPIO_Pin_7
#define OLED_GPIO_PORT       GPIOB

/* 字体大小选项 */
typedef enum {
    FONT_6x8 = 0,   /* 6x8字体 */
    FONT_8x16 = 1   /* 8x16字体 */
} FontSize_t;

/* 颜色选项 */
typedef enum {
    OLED_COLOR_BLACK = 0,   /* 黑色 (不点亮) */
    OLED_COLOR_WHITE = 1    /* 白色 (点亮) */
} OLED_Color_t;

/* 基本操作函数 */
void OLED_Init(void);
void OLED_Clear(void);
void OLED_Display(void);

/* 像素操作 */
void OLED_DrawPixel(uint8_t x, uint8_t y, OLED_Color_t color);

/* 字符串显示 */
void OLED_ShowString(uint8_t x, uint8_t y, const char *str, FontSize_t font);
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, FontSize_t font);
void OLED_ShowFloat(uint8_t x, uint8_t y, float num, uint8_t intLen, uint8_t decLen, FontSize_t font);

/* 图形显示 */
void OLED_DrawLine(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1);
void OLED_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void OLED_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void OLED_DrawProgressBar(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t percent);

#endif /* __OLED_H */
