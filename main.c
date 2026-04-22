#include <stdint.h>

#define RCC_BASE     0x40023800
#define GPIOA_BASE   0x40020000
#define GPIOC_BASE   0x40020800
#define USART1_BASE  0x40011000

#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE + 0x44))

#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRH  (*(volatile uint32_t *)(GPIOA_BASE + 0x24))

/* =========================
   GPIOC registers
   ========================= */
#define GPIOC_MODER   (*(volatile uint32_t *)(GPIOC_BASE + 0x00))
#define GPIOC_OTYPER  (*(volatile uint32_t *)(GPIOC_BASE + 0x04))
#define GPIOC_OSPEEDR (*(volatile uint32_t *)(GPIOC_BASE + 0x08))
#define GPIOC_PUPDR   (*(volatile uint32_t *)(GPIOC_BASE + 0x0C))
#define GPIOC_ODR     (*(volatile uint32_t *)(GPIOC_BASE + 0x14))

#define USART1_SR   (*(volatile uint32_t *)(USART1_BASE + 0x00))
#define USART1_DR   (*(volatile uint32_t *)(USART1_BASE + 0x04))
#define USART1_BRR  (*(volatile uint32_t *)(USART1_BASE + 0x08))
#define USART1_CR1  (*(volatile uint32_t *)(USART1_BASE + 0x0C))

#define NVIC_ISER1 (*(volatile uint32_t *)0xE000E104)

#define BUF_SIZE 128

volatile uint32_t sys_tick = 0;

void SysTick_Handler(void)
{
    sys_tick++;
}

volatile char tx_buf[BUF_SIZE];
volatile int tx_head = 0;
volatile int tx_tail = 0;

volatile char rx_buf[BUF_SIZE];
volatile int rx_head = 0;
volatile int rx_tail = 0;

void uart_init(void)
{
    /* Enable clocks */
    RCC_AHB1ENR |= (1 << 0);   // GPIOA
    RCC_APB2ENR |= (1 << 4);   // USART1

    /* PA9, PA10 → Alternate function */
    GPIOA_MODER &= ~((3 << (9*2)) | (3 << (10*2)));
    GPIOA_MODER |=  ((2 << (9*2)) | (2 << (10*2)));

    /* AF7 (USART1) */
    GPIOA_AFRH &= ~((0xF << (4*(9-8))) | (0xF << (4*(10-8))));
    GPIOA_AFRH |=  ((7 << (4*(9-8))) | (7 << (4*(10-8))));

    /* Baud rate (16 MHz → 115200) */
    USART1_BRR = 0x8B;

    /* Enable RX, TX, RX interrupt */
    USART1_CR1 = (1 << 13) | (1 << 3) | (1 << 2) | (1 << 5);

    /* Enable USART1 interrupt (IRQ 37) */
    NVIC_ISER1 |= (1 << (37 - 32));
}

void uart_write(char c)
{
    int next = (tx_head + 1) % BUF_SIZE;

    while (next == tx_tail);  // wait if full (rare)

    tx_buf[tx_head] = c;
    tx_head = next;

    /* Enable TXE interrupt */
    USART1_CR1 |= (1 << 7);
}

void uart_print(const char *s)
{
    while (*s)
        uart_write(*s++);
}

void USART1_IRQHandler(void)
{
    /* RXNE: received data */
    if (USART1_SR & (1 << 5))
    {
        char c = USART1_DR;

        int next = (rx_head + 1) % BUF_SIZE;
        if (next != rx_tail) {
            rx_buf[rx_head] = c;
            rx_head = next;
        }
    }

    /* TXE: ready to send next byte */
    if (USART1_SR & (1 << 7))
    {
        if (tx_tail != tx_head)
        {
            USART1_DR = tx_buf[tx_tail];
            tx_tail = (tx_tail + 1) % BUF_SIZE;
        }
        else
        {
            /* No more data → disable TXE interrupt */
            USART1_CR1 &= ~(1 << 7);
        }
    }
}

int uart_read(char *c)
{
    if (rx_head == rx_tail)
        return 0;

    *c = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % BUF_SIZE;
    return 1;
}

#define SYST_CSR (*(volatile uint32_t *)0xE000E010)
#define SYST_RVR (*(volatile uint32_t *)0xE000E014)
#define SYST_CVR (*(volatile uint32_t *)0xE000E018)

void systick_init(uint32_t cpu_hz)
{
    SYST_RVR = (cpu_hz / 1000) - 1;
    SYST_CVR = 0;
    SYST_CSR = 7; // enable + interrupt + cpu clock
}

typedef struct {
    uint32_t last;
    uint32_t period;
} timer_t;

int timer_expired(timer_t *t)
{
    if ((sys_tick - t->last) >= t->period)
    {
        t->last = sys_tick;
        return 1;
    }
    return 0;
}

timer_t uart_timer = {0, 1000};

void uart_task(void)
{
    if (timer_expired(&uart_timer))
    {
        uart_print("USART1 working!\r\n");
    }
}

timer_t led_timer = {0, 500};

void led_task(void)
{
    if (timer_expired(&led_timer))
    {
        GPIOC_ODR ^= (1 << 13);
    }
}

void uart_rx_task(void)
{
    char c;

    while (uart_read(&c))
    {
        uart_write(c); // echo back
    }
}

void gpio_init(void)
{
        /* 1. Enable GPIOC clock */
    RCC_AHB1ENR |= (1 << 2);

    /* 2. Configure PC13 as output */
    GPIOC_MODER &= ~(3 << (13 * 2));
    GPIOC_MODER |=  (1 << (13 * 2));

    GPIOC_OTYPER &= ~(1 << 13);          // push-pull
    GPIOC_OSPEEDR &= ~(3 << (13 * 2));   // low speed
    GPIOC_PUPDR &= ~(3 << (13 * 2));     // no pull
}

int main(void)
{
    gpio_init();        // PC13
    uart_init();        // USART1
    systick_init(16000000);

    while (1)
    {
        led_task();
        uart_task();
        uart_rx_task();
    }
}
