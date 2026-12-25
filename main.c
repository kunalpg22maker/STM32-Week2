#include <stdint.h>
#include <stdio.h>

#define REG32(addr)  (*(volatile uint32_t *)(addr))

#define RCC_APB2ENR  REG32(0x40021018)
#define GPIOA_CRH    REG32(0x40010804)

#define USART1_SR    REG32(0x40013800)
#define USART1_DR    REG32(0x40013804)
#define USART1_BRR   REG32(0x40013808)
#define USART1_CR1   REG32(0x4001380C)

#define IOPAEN       (1u << 2)
#define USART1EN     (1u << 14)

void uart_init(void)
{
    RCC_APB2ENR |= IOPAEN | USART1EN;

    GPIOA_CRH &= ~((0xFu << 4) | (0xFu << 8));
    GPIOA_CRH |=  (0xBu << 4) | (0x4u << 8);

    USART1_BRR = 69;
    USART1_CR1 = (1u << 13) | (1u << 3) | (1u << 2);
}

void uart_putc(char c)
{
    while (!(USART1_SR & (1u << 7))) { }
    USART1_DR = c;
}

char uart_getc(void)
{
    while (!(USART1_SR & (1u << 5))) { }
    return (char)USART1_DR;
}

void uart_puts(const char *s)
{
    while (*s) {
        uart_putc(*s++);
    }
}

int _write(int fd, char *ptr, int len)
{
    (void)fd;
    for (int i = 0; i < len; i++) {
        if (ptr[i] == '\n') uart_putc('\r');
        uart_putc(ptr[i]);
    }
    return len;
}

int main(void)
{
    uart_init();
    setvbuf(stdout, NULL, _IONBF, 0);

    uart_puts("UART ready\r\n");
    uart_puts("Type something:\r\n");

    while (1) {
        char c = uart_getc();

        if (c == '\r' || c == '\n') {
            uart_puts("\r\n");
        } else {
            uart_putc(c);
        }
    }
}