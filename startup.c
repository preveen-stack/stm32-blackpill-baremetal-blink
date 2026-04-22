#include <stdint.h>

extern uint32_t _estack;
extern int main(void);

void Reset_Handler(void);
void Default_Handler(void);
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* Vector table */
__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) = {
    (void (*)(void))(&_estack), // 0: Initial SP
    Reset_Handler,              // 1: Reset
    Default_Handler,            // 2: NMI
    Default_Handler,            // 3: HardFault
    Default_Handler,            // 4: MemManage
    Default_Handler,            // 5: BusFault
    Default_Handler,            // 6: UsageFault
    0, 0, 0, 0,                 // 7–10: Reserved
    Default_Handler,            // 11: SVCall
    Default_Handler,            // 12: Debug monitor
    0,                          // 13: Reserved
    Default_Handler,            // 14: PendSV
    SysTick_Handler             // 15: SysTick ✅
};

/* Reset handler */
void Reset_Handler(void)
{
    extern uint32_t _sdata, _edata, _sbss, _ebss, _etext;

    uint32_t *src = &_etext;
    uint32_t *dst = &_sdata;

    // Copy .data
    while (dst < &_edata)
        *dst++ = *src++;

    // Zero .bss
    for (dst = &_sbss; dst < &_ebss;)
        *dst++ = 0;

    main();

    while (1);
}

void Default_Handler(void)
{
    while (1);
}


