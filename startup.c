#include <stdint.h>

extern uint32_t _estack;
extern int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Vector table */
__attribute__((section(".isr_vector")))
void (* const vector_table[])(void) = {
    (void (*)(void))(&_estack), // Initial stack pointer
    Reset_Handler,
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
