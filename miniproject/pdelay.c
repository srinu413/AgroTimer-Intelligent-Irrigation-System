
//pdelay.c
#include "ptypes.h"
#include "pdelay.h"

/* Blocking microsecond delay calibrated for 60 MHz CCLK */
void delay_us(volatile u32 n)
{
    n = n * 12;        // 12 loop iterations ˜ 1 microsecond at 60 MHz
    while (n > 0)
    {
        n--;           // Decrement volatile counter
    }
}

/* Blocking millisecond delay calibrated for 60 MHz CCLK */
void delay_ms(volatile u32 n)
{
    n = n * 12000;     // 12,000 loop iterations ˜ 1 millisecond at 60 MHz
    while (n > 0)
    {
        n--;           // Decrement volatile counter
    }
}

