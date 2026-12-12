
//padc.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

/* Configure P0.28 (AD0.1) and P0.29 (AD0.2) for 10-bit ADC */
void ADC_Init(void)
{
    PCONP   |= (1 << 12);                                // Power ON ADC0 peripheral
    PINSEL1  = (PINSEL1 & ~(0x0F << 24)) | (0x05 << 24); // Enable AD0.1 (P0.28) & AD0.2 (P0.29)
    AD0CR    = (1 << 21) | (13 << 8);                    // PDN=1, CLKDIV=13 (<= 4.5 MHz)
}

/* Perform 10-bit ADC conversion using AD0GDR with non-blocking timeout protection */
u16 ADC_Read(u8 ch)
{
    u32 val = 0, timeout = 50000;
    AD0CR = (1 << ch) | (13 << 8) | (1 << 21); // Select channel, CLKDIV=13, PDN=1
    delay_us(20);                              // Sample-and-hold settling time
    AD0CR |= (1 << 24);                        // Start conversion now (START = 001)

    do
    {
        val = AD0GDR;                          // Read Global Data Register
    } while (!(val & (1U << 31)) && --timeout); // Wait until Bit 31 (DONE) = 1

    AD0CR &= ~(1 << 24);                       // Stop conversion
    if (timeout == 0) return 0;                // Safe exit if VREF jumper missing
    return (u16)((val >> 6) & 0x3FF);          // Extract 10-bit result (Bits 15:6)
}

/* Convert AD0.1 reading into calibrated Soil Moisture % (0-100%) */
u8 Read_SoilMoisture(void)
{
    u16 raw = ADC_Read(1);                     // Read channel AD0.1 (P0.28)
    u32 pct = ((1023 - raw) * 100) / 1023;     // Invert: dry high voltage -> low %
    return (pct > 100) ? 100 : (u8)pct;
}

/* Convert AD0.2 LM35 reading (10mV/C at 3.3V Vref) into degrees Celsius */
f32 Read_Temperature(void)
{
    u16 raw = ADC_Read(2);                     // Read channel AD0.2 (P0.29)
    return ((f32)raw * 330.0f) / 1023.0f;      // 3.3V / 10mV = 330 scale factor
}

