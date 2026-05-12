# Proteus 仿真搭建指南

## 一、所需元件清单

| 元件 | 搜索关键词 | 数量 | 说明 |
|------|-----------|------|------|
| STM32F103C6/C8 | STM32F103C6 / STM32F103C8 | 1 | 主控芯片 |
| 电位器 | POT-HG | 1 | 模拟光照信号 (10kΩ) |
| LED | LED-RED | 1 | 光照强度指示 |
| 电阻 | RES | 1 | 220Ω LED限流 |
| OLED显示屏 | OLED SSD1306 I2C | 1 | 128x64 I2C接口 |
| 电容 | CAP | 若干 | 100nF去耦电容 |
| 电源 | POWER | 1 | +3.3V和GND |

> **注意**: Proteus 8.x 及以上版本自带SSD1306 OLED模型，搜索 "OLED" 或 "SSD1306" 即可找到。

## 二、电路连接图

### 2.1 引脚连接表

| STM32引脚 | 连接目标 | 说明 |
|-----------|----------|------|
| PA0 | 电位器中间抽头 (wiper) | ADC1通道0输入，模拟光照信号 |
| PA1 | 电位器上端 (+3.3V) | - |
| PA2 | 电位器下端 (GND) | - |
| PB0 | LED正极 (经220Ω电阻) | LED输出指示 |
| PB6 (SCL) | OLED SCL | I2C1时钟线 |
| PB7 (SDA) | OLED SDA | I2C1数据线 |
| VDD/VSS | +3.3V / GND | 电源 |
| OSC_IN/OSC_OUT | 8MHz晶振 + 22pF电容 | 外部晶振 (可选，可用内部RC) |
| NRST | 10kΩ上拉到3.3V | 复位引脚 |

### 2.2 电路原理图描述

```
+3.3V
  │
  ├──── POT-HG ──── GND
  │       │
  │       └──────── PA0 (ADC输入)
  │
  ├──── STM32F103C8 ──── PB0 ──── 220Ω ──── LED ──── GND
  │         │
  │         ├── PB6 (SCL) ──── OLED SCL
  │         └── PB7 (SDA) ──── OLED SDA
  │
  └──── +3.3V (所有VDD引脚)
  
GND ──── VSS (所有VSS引脚)
```

## 三、Proteus 操作步骤

### 步骤1: 新建Proteus工程

1. 打开 Proteus 8.x
2. 点击 "New Project" → 输入项目名称 "Light_Detector"
3. 选择 "Create a schematic from the selected template" → 选择 "Landscape"
4. 点击 "Next" → 选择 "Create a PCB layout" (或跳过)
5. 点击 "Finish"

### 步骤2: 添加元件

1. 点击左侧 "Component Mode" 按钮 (或按 P 键)
2. 在 "Keywords" 搜索框输入以下元件并添加：
   - `STM32F103C6` 或 `STM32F103C8`
   - `POT-HG` (电位器)
   - `LED-RED`
   - `RES` (电阻，设为220Ω)
   - `OLED` 或 `SSD1306` (I2C OLED)
   - `CAP` (电容，100nF)
   - `CRYSTAL` (8MHz，可选)

### 步骤3: 连接电路

按照上面的引脚连接表，用导线连接各元件。

**关键连接检查点：**
- [ ] PA0 连接到电位器中间抽头
- [ ] 电位器两端分别接3.3V和GND
- [ ] PB0 通过220Ω电阻连接LED正极，LED负极接GND
- [ ] PB6 连接 OLED SCL
- [ ] PB7 连接 OLED SDA
- [ ] OLED VCC 接3.3V，GND 接GND
- [ ] STM32 所有VDD接3.3V，所有VSS接GND
- [ ] NRST 通过10kΩ上拉到3.3V

### 步骤4: 配置STM32F103C6

1. 双击 STM32F103C6 芯片
2. 在 "Program File" 中选择编译生成的HEX文件：
   ```
   ..\Keil_Project\Output\Light_Detector.hex
   ```
3. **重要**: 设置晶振频率为 `72MHz` (在 "Clock Frequency" 中设置)
4. 点击 "OK"

### 步骤5: 运行仿真

1. 点击左下角的 "Play" 按钮 (或按 F12) 开始仿真
2. 旋转电位器，观察：
   - OLED 上显示的光照百分比变化
   - LED 闪烁频率随光照值变化

## 四、仿真效果验证

| 电位器位置 | 模拟光照 | OLED显示 | LED闪烁 |
|-----------|---------|----------|---------|
| 旋到最左 (0V) | 0% (全黑) | Light: 0% | 最慢 (1秒/次) |
| 旋到1/4 | ~25% | Light: 25% | 较慢 (600ms/次) |
| 旋到中间 | ~50% | Light: 50% | 中等 (300ms/次) |
| 旋到3/4 | ~75% | Light: 75% | 较快 (150ms/次) |
| 旋到最右 (3.3V) | ~100% | Light: 100% | 最快 (80ms/次) |

## 五、常见问题

### Q1: 仿真运行时OLED不显示
- 检查I2C地址是否正确 (SSD1306默认地址0x3C，即7位地址)
- 检查PB6/PB7连接是否正确
- 检查OLED的VCC和GND连接

### Q2: LED不闪烁
- 检查PB0到LED的连接
- 检查LED极性 (长脚为正极)
- 检查220Ω限流电阻

### Q3: ADC读数始终为0或4095
- 检查电位器连接：两端接3.3V和GND，中间接PA0
- 检查PA0是否配置为模拟输入

### Q4: 编译错误
- 确保Keil MDK已安装STM32F1xx_DFP包
- 确保工程配置中定义了 `USE_STDPERIPH_DRIVER, STM32F10X_MD`
