;******************************************************************************
; 文件名: startup_stm32f10x_md.s
; 描述: STM32F10x 中等容量 (Medium Density) 启动文件
;       适用于 STM32F103C8/C6 等芯片
;******************************************************************************

; 堆栈配置
Stack_Size      EQU     0x00000400

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp

; 堆配置
Heap_Size       EQU     0x00000200

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit

                PRESERVE8
                THUMB

; 中断向量表
                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors
                EXPORT  __Vectors_End
                EXPORT  __Vectors_Size

__Vectors       DCD     __initial_sp                    ; 栈顶指针
                DCD     Reset_Handler                   ; 复位中断
                DCD     NMI_Handler                     ; NMI
                DCD     HardFault_Handler               ; 硬错误
                DCD     MemManage_Handler               ; 内存管理错误
                DCD     BusFault_Handler                ; 总线错误
                DCD     UsageFault_Handler              ; 使用错误
                DCD     0                               ; 保留
                DCD     0                               ; 保留
                DCD     0                               ; 保留
                DCD     0                               ; 保留
                DCD     SVC_Handler                     ; SVCall
                DCD     DebugMon_Handler                ; 调试监视器
                DCD     0                               ; 保留
                DCD     PendSV_Handler                  ; PendSV
                DCD     SysTick_Handler                 ; SysTick

                ; 外部中断
                DCD     WWDG_IRQHandler                 ; 窗口看门狗
                DCD     PVD_IRQHandler                  ; PVD
                DCD     TAMPER_IRQHandler               ; 篡改
                DCD     RTC_IRQHandler                  ; RTC
                DCD     FLASH_IRQHandler                ; Flash
                DCD     RCC_IRQHandler                  ; RCC
                DCD     EXTI0_IRQHandler                ; EXTI0
                DCD     EXTI1_IRQHandler                ; EXTI1
                DCD     EXTI2_IRQHandler                ; EXTI2
                DCD     EXTI3_IRQHandler                ; EXTI3
                DCD     EXTI4_IRQHandler                ; EXTI4
                DCD     DMA1_Channel1_IRQHandler        ; DMA1通道1
                DCD     DMA1_Channel2_IRQHandler        ; DMA1通道2
                DCD     DMA1_Channel3_IRQHandler        ; DMA1通道3
                DCD     DMA1_Channel4_IRQHandler        ; DMA1通道4
                DCD     DMA1_Channel5_IRQHandler        ; DMA1通道5
                DCD     DMA1_Channel6_IRQHandler        ; DMA1通道6
                DCD     DMA1_Channel7_IRQHandler        ; DMA1通道7
                DCD     ADC1_2_IRQHandler               ; ADC1和ADC2
                DCD     USB_HP_CAN1_TX_IRQHandler       ; USB高优先级/CAN1 TX
                DCD     USB_LP_CAN1_RX0_IRQHandler      ; USB低优先级/CAN1 RX0
                DCD     CAN1_RX1_IRQHandler             ; CAN1 RX1
                DCD     CAN1_SCE_IRQHandler             ; CAN1 SCE
                DCD     EXTI9_5_IRQHandler              ; EXTI9-5
                DCD     TIM1_BRK_IRQHandler             ; TIM1刹车
                DCD     TIM1_UP_IRQHandler              ; TIM1更新
                DCD     TIM1_TRG_COM_IRQHandler         ; TIM1触发/通信
                DCD     TIM1_CC_IRQHandler              ; TIM1捕获/比较
                DCD     TIM2_IRQHandler                 ; TIM2
                DCD     TIM3_IRQHandler                 ; TIM3
                DCD     TIM4_IRQHandler                 ; TIM4
                DCD     I2C1_EV_IRQHandler              ; I2C1事件
                DCD     I2C1_ER_IRQHandler              ; I2C1错误
                DCD     I2C2_EV_IRQHandler              ; I2C2事件
                DCD     I2C2_ER_IRQHandler              ; I2C2错误
                DCD     SPI1_IRQHandler                 ; SPI1
                DCD     SPI2_IRQHandler                 ; SPI2
                DCD     USART1_IRQHandler               ; USART1
                DCD     USART2_IRQHandler               ; USART2
                DCD     USART3_IRQHandler               ; USART3
                DCD     EXTI15_10_IRQHandler            ; EXTI15-10
                DCD     RTCAlarm_IRQHandler             ; RTC闹钟
                DCD     USBWakeUp_IRQHandler            ; USB唤醒
__Vectors_End

__Vectors_Size  EQU     __Vectors_End - __Vectors

                AREA    |.text|, CODE, READONLY

; 复位中断处理函数
Reset_Handler   PROC
                EXPORT  Reset_Handler             [WEAK]
                IMPORT  __main
                IMPORT  SystemInit
                LDR     R0, =SystemInit
                BLX     R0
                LDR     R0, =__main
                BX      R0
                ENDP

; 默认中断处理函数 (弱定义)
NMI_Handler             PROC   EXPORT NMI_Handler             [WEAK]   B .   ENDP
HardFault_Handler       PROC   EXPORT HardFault_Handler       [WEAK]   B .   ENDP
MemManage_Handler       PROC   EXPORT MemManage_Handler       [WEAK]   B .   ENDP
BusFault_Handler        PROC   EXPORT BusFault_Handler        [WEAK]   B .   ENDP
UsageFault_Handler      PROC   EXPORT UsageFault_Handler      [WEAK]   B .   ENDP
SVC_Handler             PROC   EXPORT SVC_Handler             [WEAK]   B .   ENDP
DebugMon_Handler        PROC   EXPORT DebugMon_Handler        [WEAK]   B .   ENDP
PendSV_Handler          PROC   EXPORT PendSV_Handler          [WEAK]   B .   ENDP
SysTick_Handler         PROC   EXPORT SysTick_Handler         [WEAK]   B .   ENDP

Default_Handler PROC
                EXPORT  WWDG_IRQHandler             [WEAK]
                EXPORT  PVD_IRQHandler              [WEAK]
                EXPORT  TAMPER_IRQHandler           [WEAK]
                EXPORT  RTC_IRQHandler              [WEAK]
                EXPORT  FLASH_IRQHandler            [WEAK]
                EXPORT  RCC_IRQHandler              [WEAK]
                EXPORT  EXTI0_IRQHandler            [WEAK]
                EXPORT  EXTI1_IRQHandler            [WEAK]
                EXPORT  EXTI2_IRQHandler            [WEAK]
                EXPORT  EXTI3_IRQHandler            [WEAK]
                EXPORT  EXTI4_IRQHandler            [WEAK]
                EXPORT  DMA1_Channel1_IRQHandler    [WEAK]
                EXPORT  DMA1_Channel2_IRQHandler    [WEAK]
                EXPORT  DMA1_Channel3_IRQHandler    [WEAK]
                EXPORT  DMA1_Channel4_IRQHandler    [WEAK]
                EXPORT  DMA1_Channel5_IRQHandler    [WEAK]
                EXPORT  DMA1_Channel6_IRQHandler    [WEAK]
                EXPORT  DMA1_Channel7_IRQHandler    [WEAK]
                EXPORT  ADC1_2_IRQHandler           [WEAK]
                EXPORT  USB_HP_CAN1_TX_IRQHandler   [WEAK]
                EXPORT  USB_LP_CAN1_RX0_IRQHandler  [WEAK]
                EXPORT  CAN1_RX1_IRQHandler         [WEAK]
                EXPORT  CAN1_SCE_IRQHandler         [WEAK]
                EXPORT  EXTI9_5_IRQHandler          [WEAK]
                EXPORT  TIM1_BRK_IRQHandler         [WEAK]
                EXPORT  TIM1_UP_IRQHandler          [WEAK]
                EXPORT  TIM1_TRG_COM_IRQHandler     [WEAK]
                EXPORT  TIM1_CC_IRQHandler          [WEAK]
                EXPORT  TIM2_IRQHandler             [WEAK]
                EXPORT  TIM3_IRQHandler             [WEAK]
                EXPORT  TIM4_IRQHandler             [WEAK]
                EXPORT  I2C1_EV_IRQHandler          [WEAK]
                EXPORT  I2C1_ER_IRQHandler          [WEAK]
                EXPORT  I2C2_EV_IRQHandler          [WEAK]
                EXPORT  I2C2_ER_IRQHandler          [WEAK]
                EXPORT  SPI1_IRQHandler             [WEAK]
                EXPORT  SPI2_IRQHandler             [WEAK]
                EXPORT  USART1_IRQHandler           [WEAK]
                EXPORT  USART2_IRQHandler           [WEAK]
                EXPORT  USART3_IRQHandler           [WEAK]
                EXPORT  EXTI15_10_IRQHandler        [WEAK]
                EXPORT  RTCAlarm_IRQHandler         [WEAK]
                EXPORT  USBWakeUp_IRQHandler        [WEAK]

WWDG_IRQHandler
PVD_IRQHandler
TAMPER_IRQHandler
RTC_IRQHandler
FLASH_IRQHandler
RCC_IRQHandler
EXTI0_IRQHandler
EXTI1_IRQHandler
EXTI2_IRQHandler
EXTI3_IRQHandler
EXTI4_IRQHandler
DMA1_Channel1_IRQHandler
DMA1_Channel2_IRQHandler
DMA1_Channel3_IRQHandler
DMA1_Channel4_IRQHandler
DMA1_Channel5_IRQHandler
DMA1_Channel6_IRQHandler
DMA1_Channel7_IRQHandler
ADC1_2_IRQHandler
USB_HP_CAN1_TX_IRQHandler
USB_LP_CAN1_RX0_IRQHandler
CAN1_RX1_IRQHandler
CAN1_SCE_IRQHandler
EXTI9_5_IRQHandler
TIM1_BRK_IRQHandler
TIM1_UP_IRQHandler
TIM1_TRG_COM_IRQHandler
TIM1_CC_IRQHandler
TIM2_IRQHandler
TIM3_IRQHandler
TIM4_IRQHandler
I2C1_EV_IRQHandler
I2C1_ER_IRQHandler
I2C2_EV_IRQHandler
I2C2_ER_IRQHandler
SPI1_IRQHandler
SPI2_IRQHandler
USART1_IRQHandler
USART2_IRQHandler
USART3_IRQHandler
EXTI15_10_IRQHandler
RTCAlarm_IRQHandler
USBWakeUp_IRQHandler
                B       .
                ENDP

; 堆初始化
                AREA    |.text|, CODE, READONLY
                IMPORT  __use_two_region_memory
                EXPORT  __user_initial_stackheap

__user_initial_stackheap
                LDR     R0, =Heap_Mem
                LDR     R1, =(Stack_Mem + Stack_Size)
                LDR     R2, =Heap_Size
                LDR     R3, =Stack_Mem
                BX      LR

                ALIGN
                END
