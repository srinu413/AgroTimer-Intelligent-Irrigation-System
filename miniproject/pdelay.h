#include "ptypes.h"

/* Blocking Delay Function Prototypes (Calibrated for 60 MHz CCLK) */
void delay_us(volatile u32 n); // Microsecond blocking delay (n * 12)
void delay_ms(volatile u32 n); // Millisecond blocking delay (n * 12000)
