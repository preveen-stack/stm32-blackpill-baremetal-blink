#include <stdint.h>

/* =========================
   Peripheral base addresses
   ========================= */
#define RCC_BASE     0x40023800
#define GPIOC_BASE   0x40020800
#define SYSTICK_BASE 0xE000E010

/* =========================
   RCC registers
   ========================= */
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30))

/* =========================
   GPIOC registers
   ========================= */
#define GPIOC_MODER   (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_OTYPER  (*(volatile uint32_t *)(GPIOC_BASE + 0x04))
#define GPIOC_OSPEEDR (*(volatile uint32_t *)(GPIOC_BASE + 0x08))
#define GPIOC_PUPDR   (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
#define GPIOC_ODR     (*(volatile uint32_t *)(GPIOC_BASE + 0x14))

/* =========================
   SysTick registers
   ========================= */
#define SYST_CSR (*(volatile uint32_t *)(SYSTICK_BASE + 0x00))
#define SYST_RVR (*(volatile uint32_t *)(SYSTICK_BASE + 0x04))
#define SYST_CVR (*(volatile uint32_t *)(SYSTICK_BASE + 0x08))

/* =========================
   Global tick (1 ms)
   ========================= */
volatile uint32_t sys_tick = 0;

/* =========================
   SysTick Handler
   ========================= */
void SysTick_Handler(void)
{
    sys_tick++;   // increments every 1 ms
}

/* =========================
   SysTick init (1 ms tick)
   ========================= */
void systick_init(uint32_t cpu_hz)
{
    uint32_t reload = (cpu_hz / 1000) - 1;

    SYST_RVR = reload;   // reload value
    SYST_CVR = 0;        // clear current value

    /* Enable SysTick:
       bit 2 = CLKSOURCE (processor clock)
       bit 1 = TICKINT   (enable interrupt)
       bit 0 = ENABLE
    */
    SYST_CSR = (1 << 2) | (1 << 1) | (1 << 0);
}

/* =========================
   Delay using SysTick (non-busy-wait friendly)
   ========================= */
void delay_ms(uint32_t ms)
{
    uint32_t start = sys_tick;
    while ((sys_tick - start) < ms);
}

void toggle_led(void) {
     GPIOC_ODR ^= (1 << 13);
}

/* =========================
   Main
   ========================= */
int main(void)
{
    /* 1. Enable GPIOC clock */
    RCC_AHB1ENR |= (1 << 2);

    /* 2. Configure PC13 as output */
    GPIOC_MODER &= ~(3 << (13 * 2));
    GPIOC_MODER |=  (1 << (13 * 2));

    GPIOC_OTYPER &= ~(1 << 13);          // push-pull
    GPIOC_OSPEEDR &= ~(3 << (13 * 2));   // low speed
    GPIOC_PUPDR &= ~(3 << (13 * 2));     // no pull

    /* 3. Init SysTick (assuming 16 MHz HSI clock) */
    systick_init(16000000);

    uint32_t last = 0;

    while(1) {
        if ((sys_tick - last)  >= 500) {
            last = sys_tick;
            toggle_led();
        }

        // cpu is free to do other work here
    }
}


