#include <stdint.h>

/* =========================
   Symbols from linker
   ========================= */
extern uint32_t _estack;
extern int main(void);

/* =========================
   Core handlers
   ========================= */
void Reset_Handler(void);
void Default_Handler(void);

/* Weak aliases for all handlers */
void NMI_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)      __attribute__((weak, alias("Default_Handler")));

/* External IRQs (only listing up to USART2 for now) */
void WWDG_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void)     __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void)       __attribute__((weak, alias("Default_Handler")));
void CAN1_TX_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void CAN1_RX0_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void CAN1_RX1_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void CAN1_SCE_IRQHandler(void)  __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void)__attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void)   __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void)      __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void)    __attribute__((weak, alias("Default_Handler")));
void USART2_Handler(void)       __attribute__((weak, alias("Default_Handler"))); // <-- YOUR UART

/* =========================
   Vector table
   ========================= */
__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) = {
    /* Core exceptions */
    (void (*)(void))(&_estack), // 0
    Reset_Handler,              // 1
    NMI_Handler,                // 2
    HardFault_Handler,          // 3
    MemManage_Handler,          // 4
    BusFault_Handler,           // 5
    UsageFault_Handler,         // 6
    0, 0, 0, 0,                 // 7-10
    SVC_Handler,                // 11
    DebugMon_Handler,           // 12
    0,                          // 13
    PendSV_Handler,             // 14
    SysTick_Handler,            // 15

    /* External interrupts (IRQ 0+) */
    WWDG_IRQHandler,            // 16
    PVD_IRQHandler,             // 17
    TAMP_STAMP_IRQHandler,      // 18
    RTC_WKUP_IRQHandler,        // 19
    FLASH_IRQHandler,           // 20
    RCC_IRQHandler,             // 21
    EXTI0_IRQHandler,           // 22
    EXTI1_IRQHandler,           // 23
    EXTI2_IRQHandler,           // 24
    EXTI3_IRQHandler,           // 25
    EXTI4_IRQHandler,           // 26
    DMA1_Stream0_IRQHandler,    // 27
    DMA1_Stream1_IRQHandler,    // 28
    DMA1_Stream2_IRQHandler,    // 29
    DMA1_Stream3_IRQHandler,    // 30
    DMA1_Stream4_IRQHandler,    // 31
    DMA1_Stream5_IRQHandler,    // 32
    DMA1_Stream6_IRQHandler,    // 33
    ADC_IRQHandler,             // 34
    CAN1_TX_IRQHandler,         // 35
    CAN1_RX0_IRQHandler,        // 36
    CAN1_RX1_IRQHandler,        // 37
    CAN1_SCE_IRQHandler,        // 38
    EXTI9_5_IRQHandler,         // 39
    TIM1_BRK_TIM9_IRQHandler,   // 40
    TIM1_UP_TIM10_IRQHandler,   // 41
    TIM1_TRG_COM_TIM11_IRQHandler,// 42
    TIM1_CC_IRQHandler,         // 43
    TIM2_IRQHandler,            // 44
    TIM3_IRQHandler,            // 45
    TIM4_IRQHandler,            // 46
    I2C1_EV_IRQHandler,         // 47
    I2C1_ER_IRQHandler,         // 48
    I2C2_EV_IRQHandler,         // 49
    I2C2_ER_IRQHandler,         // 50
    SPI1_IRQHandler,            // 51
    SPI2_IRQHandler,            // 52
    USART1_IRQHandler,          // 53
    USART2_Handler              // 54 ✅
};

/* =========================
   Reset Handler
   ========================= */
void Reset_Handler(void)
{
    extern uint32_t _sdata, _edata, _sbss, _ebss, _etext;

    uint32_t *src = &_etext;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
        *dst++ = *src++;

    for (dst = &_sbss; dst < &_ebss;)
        *dst++ = 0;

    main();

    while (1);
}

/* =========================
   Default Handler
   ========================= */
void Default_Handler(void)
{
    while (1);
}