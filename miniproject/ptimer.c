
//ptimer.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

volatile u32 sys_uptime_sec = 0; // Monotonic 1-second runtime stopwatch

/* Timer0 ISR: triggers automatically every 1.000 second */
void Timer0_ISR(void) __irq
{
    sys_uptime_sec++;   // Increment elapsed runtime seconds
    T0IR = 0x01;        // Clear MR0 interrupt flag inside Timer0
    VICVectAddr = 0x00; // Acknowledge interrupt completion to VIC
}

/* Initialize Timer0 for 1-second periodic interrupt at 15 MHz PCLK */
void Timer0_Init(void)
{
    T0TCR = 0x02;       // Reset Timer0 counter
    T0PR  = 15000 - 1;  // 15,000 cycles at 15 MHz = 1 ms tick
    T0MR0 = 1000;       // Match at 1,000 ms = 1 second
    T0MCR = 0x03;       // Interrupt (Bit 0) + Reset TC (Bit 1) on MR0

    VICVectAddr2 = (u32)Timer0_ISR; // Assign Timer0_ISR to VIC Slot 2
    VICVectCntl2 = (1 << 5) | 4;    // Enable Slot 2 for Channel 4 (Timer0)
    VICIntEnable |= (1 << 4);       // Enable Timer0 interrupt in VIC

    T0TCR = 0x01;       // Start Timer0 counting
}

