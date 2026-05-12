# 基于STM32的简易光照强度检测仪

## 项目简介

由于硬件条件限制（仅有STM32最小系统板和LED），本项目采用 **Proteus仿真** 方式实现基于STM32的简易光照强度检测仪。

通过 **电位器** 模拟光敏电阻的光照信号变化，STM32的ADC采集电压值，换算为光照百分比（0~100%），在 **OLED屏幕** 上实时显示，同时 **LED闪烁频率** 随光照强度变化（光照越强闪烁越快）。

## 系统功能

| 功能 | 说明 |
|------|------|
| 光照测量 | 电位器模拟，0~100%范围 |
| 实时显示 | SSD1306 OLED (128x64, I2C) |
| LED指示 | 光照越强，LED闪烁越快 |
| 数字滤波 | 10次采样均值滤波 |
| 状态提示 | OLED显示 Dark/Dim/Normal/Bright/Very Bright |

## 硬件连接

| STM32引脚 | 连接 |
|-----------|------|
| PA0 | 电位器中间抽头 (ADC输入) |
| PB0 | LED (经220Ω电阻) |
| PB6 | OLED SCL |
| PB7 | OLED SDA |

## 项目结构

```
基于STM32的简易光照强度检测仪/
├── Keil_Project/                # Keil MDK工程
│   ├── Project.uvprojx          # 工程文件 (用Keil打开)
│   ├── startup_stm32f10x_md.s   # 启动文件
│   └── src/
│       ├── main.c               # 主程序
│       ├── adc.c / adc.h        # ADC驱动
│       ├── oled.c / oled.h      # OLED驱动 (SSD1306)
│       ├── led.c / led.h        # LED控制
│       └── delay.c / delay.h    # 延时函数
├── Proteus_Simulation/          # Proteus仿真
│   └── Proteus搭建指南.md       # 仿真搭建详细说明
├── 设计报告/
│   └── 基于STM32的简易光照强度检测仪_设计报告.md
└── README.md
```

## 使用步骤

### 1. Keil MDK编译
1. 打开 `Keil_Project/Project.uvprojx`
2. 编译项目 (F7)，生成HEX文件到 `Output/` 目录
3. 确保编译无错误

### 2. Proteus仿真
1. 打开 Proteus 8.x，新建工程
2. 按 `Proteus搭建指南.md` 搭建电路
3. 加载编译生成的HEX文件
4. 运行仿真，旋转电位器测试

### 3. 效果验证
- 旋转电位器 → OLED显示光照百分比变化
- LED闪烁频率随光照值变化
- 光照0%时最慢，100%时最快

## 开发环境

- **IDE**: Keil MDK-ARM V5
- **编译器**: ARMCC / ARMCLANG
- **固件库**: STM32标准外设库 V3.5
- **仿真**: Proteus 8.x
- **芯片**: STM32F103C8 (Cortex-M3, 72MHz)
