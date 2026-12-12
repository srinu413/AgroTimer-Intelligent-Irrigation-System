

//pkeypad.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

/* 4x4 Matrix Keypad Character Lookup Table */
static const u8 keymap[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

/* Configure 8 Continuous Pins: Rows (P1.24-P1.27) Outputs, Cols (P1.28-P1.31) Inputs */
void Keypad_Init(void)
{
    PINSEL2 &= ~(1 << 3);      // Force P1.16..P1.31 to GPIO mode
    IODIR1  |= (0x0FU << 24);  // Rows P1.24..P1.27 as Outputs
    IODIR1  &= ~(0x0FU << 28); // Cols P1.28..P1.31 as Inputs
    IOSET1   = (0x0FU << 24);  // Set all rows HIGH initially
}

/* Scan 4x4 matrix keypad with 20ms debounce and wait-for-release */
u8 Keypad_GetKey(void)
{
    u8 r, c;
    u32 cols;
    for (r = 0; r < 4; r++)
    {
        IOSET1 = (0x0FU << 24);            // Set all rows HIGH
        IOCLR1 = (1U << (24 + r));         // Drive active row r LOW
        delay_us(10);                      // Signal settling time
        cols = (IOPIN1 >> 28) & 0x0F;      // Read 4 column pins (P1.28..P1.31)
        if (cols != 0x0F)                  // Key press detected if any column is LOW
        {
            delay_ms(20);                  // 20ms mechanical debounce delay
            cols = (IOPIN1 >> 28) & 0x0F;  // Re-verify press
            if (cols != 0x0F)
            {
                for (c = 0; c < 4; c++)
                {
                    if (!(cols & (1 << c))) // Identify which column is LOW
                    {
                        while (((IOPIN1 >> 28) & 0x0F) != 0x0F); // Wait key release
                        IOSET1 = (0x0FU << 24);
                        return keymap[r][c]; // Return matched ASCII character
                    }
                }
            }
        }
    }
    IOSET1 = (0x0FU << 24);
    return 0;                              // No key pressed
}

