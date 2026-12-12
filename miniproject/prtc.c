
//prtc.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

/* Define LPC2148 Reset Source Identification Register (0xE01FC180) */
#define RSIR (*((volatile unsigned long *) 0xE01FC180))

/* Initialize Internal RTC:
 * - Power OFF -> ON (POR): Preserves updated time via 3V VBAT coin battery
 * - RESET Button (EXTR)  : Resets clock to 05:59:50 (10s before 06:00 schedule)
 */
void RTC_Init(void)
{
    PCONP |= (1 << 9);              // Power ON RTC peripheral (PCRTC = 1)

    /* 1. External RESET button pressed (EXTR=1 and NOT Power-On POR=0) */
    if ((RSIR & (1 << 1)) && !(RSIR & (1 << 0)))
    {
        CCR   = 0x02;               // Stop & reset RTC counter
        DOM   = 9;                  // Date: 09/12/2026
        MONTH = 12;
        YEAR  = 2026;
        HOUR  = 5;                  // Reset Time to 05:59:50 (5 o'clock)
        MIN   = 59;
        SEC   = 50;
    }
    /* 2. Power OFF -> ON (POR=1): Keep VBAT time unless battery was removed */
    else if (YEAR < 2026 || YEAR > 2099)
    {
        CCR   = 0x02;               // Stop & reset RTC counter
        DOM   = 9;                  // Default Date: 09/12/2026
        MONTH = 12;
        YEAR  = 2026;
        HOUR  = 5;                  // Default Time: 05:59:50
        MIN   = 59;
        SEC   = 50;
    }

    RSIR    = 0x0F;                 // Clear all reset status flags for next boot
    PREINT  = 456;                  // Integer prescaler for 15 MHz PCLK
    PREFRAC = 25024;                // Fractional prescaler
    CCR     = 0x01;                 // Enable RTC counter
}

/* Validate hours (0-23), minutes (0-59), seconds (0-59) and update RTC */
u8 RTC_ValidateAndSetTime(u8 h, u8 m, u8 s)
{
    if (h > 23 || m > 59 || s > 59) return 0; // Reject invalid time
    CCR  = 0x02;                              // Pause clock during update
    HOUR = h;
    MIN  = m;
    SEC  = s;
    CCR  = 0x01;                              // Resume clock
    return 1;
}

/* Validate calendar date including leap-year check and update RTC */
u8 RTC_ValidateAndSetDate(u8 d, u8 mo, u16 y)
{
    u8 max_d = 31;
    if (mo < 1 || mo > 12 || y < 2000 || y > 2099) return 0;
    if (mo == 4 || mo == 6 || mo == 9 || mo == 11) max_d = 30;
    else if (mo == 2)
    {
        u8 leap = ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0));
        max_d = leap ? 29 : 28;
    }
    if (d < 1 || d > max_d) return 0;         // Reject invalid day for month

    CCR   = 0x02;                             // Pause clock during update
    DOM   = d;
    MONTH = mo;
    YEAR  = y;
    CCR   = 0x01;                             // Resume clock
    return 1;
}
