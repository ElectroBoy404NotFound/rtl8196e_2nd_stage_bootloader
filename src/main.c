#include "stdint.h"

#define UART_BASE ((volatile unsigned int*)0xB8002000)
#define UART_LSR (*(volatile uint32_t *)0xB8002014)
#define UART_LSR_THRE (1 << 29)

extern uint8_t __bss_start__;
extern uint8_t __bss_end__;

void put_char(char c) {
    *UART_BASE = ((unsigned int) c) << 24;
    while ((UART_LSR & UART_LSR_THRE) == 0);
}

int cmain(void) {
    *UART_BASE = ((unsigned int) 'a') << 24;

    put_char(0x0A);
    put_char(0x0D);
    put_char(0x40);
    put_char(0x43);

    put_char(0x0A);
    put_char(0x0D);

    if(__bss_start__ != __bss_end__) {
        put_char(0x40);

        uint8_t* bss = &__bss_start__;
        while (bss < &__bss_end__) {
            *bss++ = 0;
        }
    } else {
        put_char(0x44);
    }

    put_char(0x0A);
    put_char(0x0D);

    for (unsigned char c = 0x21; c <= 0x7E; c++) {
        put_char(c);
    }

    return 0;
}