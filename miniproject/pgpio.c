
//pgpio.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

const u32 PUMP_PIN  = (1 << 4);  // P0.4  -> Water Pump Relay/LED Driver
const u32 MODE_SW   = (1 << 18); // P0.18 -> Mode Switch (SW1)
const u32 MANUAL_SW = (1 << 19); // P0.19 -> Manual Watering Switch (SW2)

static volatile u8 pump_on = 0;  // Tracks current logical pump state

/* Configure Pump pin as output (default OFF) and switches as inputs */
void GPIO_Init(void)
{
    PINSEL0 &= ~(3 << 8);              // Force P0.4 to GPIO mode
    PINSEL1 &= ~((3 << 4) | (3 << 6)); // Force P0.18 and P0.19 to GPIO mode
    IODIR0  |= PUMP_PIN;               // Configure P0.4 as output
    IOCLR0   = PUMP_PIN;               // Force pump OFF immediately on startup
    pump_on  = 0;
    IODIR0  &= ~(MODE_SW | MANUAL_SW); // Configure P0.18 and P0.19 as inputs
}

/* Centralized pump actuator: blocks pump ON if emergency latch is active */
void Pump_Set(u8 state)
{
    if (state && !emergency_latched)
    {
        IOSET0 = PUMP_PIN;             // Drive P0.4 HIGH (Pump ON)
        pump_on = 1;
    }
    else
    {
        IOCLR0 = PUMP_PIN;             // Drive P0.4 LOW (Pump OFF)
        pump_on = 0;
    }
}

/* Return 1 if pump is ON, 0 if OFF */
u8 Pump_GetState(void)
{
    return pump_on;
}

/* Return current logic level (0 or 1) of Mode Switch on P0.18 */
u8 Read_ModeSwitch(void)
{
    return (IOPIN0 & MODE_SW) ? 1 : 0;
}

/* Return current logic level (0 or 1) of Manual Switch on P0.19 */
u8 Read_ManualSwitch(void)
{
    return (IOPIN0 & MANUAL_SW) ? 1 : 0;
}

