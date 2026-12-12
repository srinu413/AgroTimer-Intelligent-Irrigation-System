//pinterrupt.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

volatile u8 config_req_flag   = 0; // Set by SW3 (EINT1 on P0.3)
volatile u8 emergency_latched = 0; // Set by SW4 (EINT2 on P0.7)

/* VIC Slot 0 (Highest Priority): EINT2 Emergency Stop on P0.7 (SW4) */
void EINT2_ISR(void) __irq
{
    /* Block false trigger if SW3 (P0.3) is pressed or Config Menu is active */
    if (!config_req_flag && (IOPIN0 & (1 << 3)))
    {
        delay_ms(30);               // Debounce electrical bounce
        if (!(IOPIN0 & (1 << 7)) && (IOPIN0 & (1 << 3)) && !config_req_flag)
        {
            IOCLR0 = (1 << 4);      // Immediately shut off pump pin P0.4
            emergency_latched = 1;  // Latch emergency stop state
            Pump_Set(0);            // Sync logical pump state
        }
    }
    EXTINT = (1 << 2);              // Clear EINT2 interrupt flag
    VICVectAddr = 0x00;             // Acknowledge VIC
}

/* VIC Slot 1 (Lower Priority): EINT1 Config Request on P0.3 (SW3) */
void EINT1_ISR(void) __irq
{
    delay_ms(20);                   // Debounce electrical glitch
    if (!(IOPIN0 & (1 << 3)) && !emergency_latched)
    {
        config_req_flag = 1;        // Signal main loop to open config menu
        EXTINT = (1 << 2);          // Clear any crosstalk glitch on EINT2
    }
    EXTINT = (1 << 1);              // Clear EINT1 interrupt flag
    VICVectAddr = 0x00;             // Acknowledge VIC
}

/* Configure P0.3 (EINT1) and P0.7 (EINT2) as falling-edge vectored IRQs */
void ExtInt_Init(void)
{
    PINSEL0 = (PINSEL0 & ~((3 << 6) | (3 << 14))) | (3 << 6) | (3 << 14); // P0.3->EINT1 (11), P0.7->EINT2 (11)
    EXTMODE  |= (1 << 1) | (1 << 2);       // Edge-sensitive mode for EINT1 & EINT2
    EXTPOLAR &= ~((1 << 1) | (1 << 2));    // Falling-edge triggered (active-low)
    VICIntSelect = 0x00000000;             // Route all interrupts as Vectored IRQ

    VICVectAddr0 = (u32)EINT2_ISR;         // Slot 0 (Highest) -> EINT2 (Channel 16)
    VICVectCntl0 = (1 << 5) | 16;

    VICVectAddr1 = (u32)EINT1_ISR;         // Slot 1 (Lower) -> EINT1 (Channel 15)
    VICVectCntl1 = (1 << 5) | 15;

    EXTINT = (1 << 1) | (1 << 2);          // Clear startup edge glitches before enabling
    VICIntEnable |= (1 << 15) | (1 << 16); // Enable EINT1 & EINT2 in VIC

    emergency_latched = 0;                 // Ensure system starts unlocked
}
