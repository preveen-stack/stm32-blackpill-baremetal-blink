#include <stdint.h>

/* =========================
   Peripheral base addresses
   ========================= */
#define RCC_BASE    0x40023800
#define GPIOC_BASE  0x40020800

/* =========================
   RCC registers
   ========================= */
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30))

/* =========================
   GPIOC registers
   ========================= */
#define GPIOC_MODER (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_OTYPER (*(volatile uint32_t *)(GPIOC_BASE + 0x04))
#define GPIOC_OSPEEDR (*(volatile uint32_t *)(GPIOC_BASE + 0x08))
#define GPIOC_PUPDR (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
#define GPIOC_ODR (*(volatile uint32_t *)(GPIOC_BASE + 0x14))

/* =========================
   Simple delay
   ========================= */
void delay(volatile uint32_t count)
{
    while (count--) {
        __asm volatile ("nop");
    }
}

/* =========================
   Main
   ========================= */
int main(void)
{
    /* 1. Enable GPIOC clock */
    RCC_AHB1ENR |= (1 << 2);   // Bit 2 = GPIOCEN

    /* 2. Configure PC13 as output */

    /* Clear mode bits (2 bits per pin) */
    GPIOC_MODER &= ~(3 << (13 * 2));

    /* Set as general purpose output (01) */
    GPIOC_MODER |=  (1 << (13 * 2));

    /* Push-pull output */
    GPIOC_OTYPER &= ~(1 << 13);

    /* Low speed (PC13 limitation anyway) */
    GPIOC_OSPEEDR &= ~(3 << (13 * 2));

    /* No pull-up, no pull-down */
    GPIOC_PUPDR &= ~(3 << (13 * 2));

    /* 3. Blink loop */
    while (1)
    {
        /* LED ON (usually active LOW) */
        GPIOC_ODR &= ~(1 << 13);
        delay(3000000);

        /* LED OFF */
        GPIOC_ODR |= (1 << 13);
        delay(3000000);
    }
}
