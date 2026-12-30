#include <stdint.h>

/* RCC (Reset & Clock Control) registers */
#define RCC_BASE        0x40023800UL
#define RCC_AHB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x30))
#define RCC_APB1ENR     (*(volatile uint32_t *)(RCC_BASE + 0x40))

/* GPIOA registers */
#define GPIOA_BASE      0x40020000UL
#define GPIOA_MODER     (*(volatile uint32_t *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL      (*(volatile uint32_t *)(GPIOA_BASE + 0x20))

/* USART2 registers */
#define USART2_BASE     0x40004400UL
#define USART2_SR       (*(volatile uint32_t *)(USART2_BASE + 0x00))
#define USART2_DR       (*(volatile uint32_t *)(USART2_BASE + 0x04))
#define USART2_BRR      (*(volatile uint32_t *)(USART2_BASE + 0x08))
#define USART2_CR1      (*(volatile uint32_t *)(USART2_BASE + 0x0C))

static void uart2_init(void) {
    /* 1. Enable GPIOA clock (bit 0) and USART2 clock (bit 17) */
    RCC_AHB1ENR |= (1U << 0);
    RCC_APB1ENR |= (1U << 17);

    /* 2. Set PA2 to Alternate Function mode (MODER2 = 0b10) */
    GPIOA_MODER &= ~(3U << 4);
    GPIOA_MODER |=  (2U << 4);

    /* 3. Select AF7 (USART2_TX) for PA2 in AFRL (bits 11:8) */
    GPIOA_AFRL &= ~(0xFU << 8);
    GPIOA_AFRL |=  (7U   << 8);

    /* 4. Set baud rate: 16 MHz / 115200 ≈ 139 (0x8B) */
    USART2_BRR = 0x8B;

    /* 5. Enable USART2 (UE = bit 13) and Transmitter (TE = bit 3) */
    USART2_CR1 = (1U << 13) | (1U << 3);
}

static void uart2_putc(char c) {
    /* Wait until TXE (bit 7: Transmit Data Register Empty) is 1 */
    while (!(USART2_SR & (1U << 7)));
    USART2_DR = (uint32_t)c;
}

static void uart2_puts(const char *s) {
    while (*s) {
        uart2_putc(*s++);
    }
}

int main(void) {
    uart2_init();
    uart2_puts("Hello from STM32F4 bare-metal in Renode!\r\n");

    while (1) {
        /* Idle loop */
    }
}