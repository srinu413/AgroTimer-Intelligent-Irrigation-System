//plcd.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

/* Hardware Pin Definitions (Vector Institute Board: Port 0 Data, Port 1 Control) */
const u32 LCD_DATA_MASK = (0xFF << 8); // P0.8 to P0.15 -> LCD D0 to D7
const u32 LCD_RS        = (1 << 22);   // P1.22 -> Register Select (RS)
const u32 LCD_EN        = (1 << 23);   // P1.23 -> Enable (E)

/* HD44780 LCD Command Bytes */
const u8 LCD_CLEAR      = 0x01; // Clear display
const u8 LCD_HOME       = 0x02; // Return cursor home
const u8 LCD_ENTRY_INC  = 0x06; // Auto-increment cursor right
const u8 LCD_DISP_ON    = 0x0C; // Display ON, Cursor OFF
const u8 LCD_DISP_OFF   = 0x08; // Display OFF
const u8 LCD_CURSOR_ON  = 0x0E; // Display ON, Cursor ON
const u8 LCD_8BIT_2LINE = 0x38; // 8-bit mode, 2 lines, 5x7 font
const u8 LCD_LINE1_POS0 = 0x80; // DDRAM start address for Row 1
const u8 LCD_LINE2_POS0 = 0xC0; // DDRAM start address for Row 2

/* Send an 8-bit command byte to the physical LCD */
void LCD_Cmd(u8 cmd)
{
    IOCLR0 = LCD_DATA_MASK;          // Clear data lines P0.8..P0.15
    IOCLR1 = LCD_RS;                 // RS = 0 (Command mode)
    IOSET0 = ((u32)cmd << 8);        // Place command byte on P0.8..P0.15
    delay_us(20);                    // Data setup time
    IOSET1 = LCD_EN;                 // E = 1 (P1.23)
    delay_us(50);                    // Wide enable pulse for physical LCD
    IOCLR1 = LCD_EN;                 // Falling edge latches command
    delay_ms(5);                     // Command execution delay
}

/* Clear the LCD screen */
void LCD_Clear(void)
{
    LCD_Cmd(LCD_CLEAR);
}

/* Send a single ASCII character to the physical LCD */
void LCD_Char(u8 dat)
{
    IOCLR0 = LCD_DATA_MASK;          // Clear data lines P0.8..P0.15
    IOSET1 = LCD_RS;                 // RS = 1 (Data mode)
    IOSET0 = ((u32)dat << 8);        // Place ASCII character on P0.8..P0.15
    delay_us(20);                    // Data setup time
    IOSET1 = LCD_EN;                 // E = 1 (P1.23)
    delay_us(50);                    // Wide enable pulse for physical LCD
    IOCLR1 = LCD_EN;                 // Falling edge latches character
    delay_us(300);                   // Character write delay
}

/* Display a null-terminated string on the LCD */
void LCD_Str(const s8 *str)
{
    while (*str)
    {
        LCD_Char((u8)*str++);        // Print each character until '\0'
    }
}

/* Display an unsigned 32-bit integer on the LCD */
void LCD_U32(u32 num)
{
    u8 buf[12];
    s32 i = 0;
    if (num == 0)
    {
        LCD_Char('0');
        return;
    }
    while (num > 0)
    {
        buf[i++] = (num % 10) + '0'; // Extract digits right-to-left as ASCII
        num /= 10;
    }
    while (--i >= 0)
    {
        LCD_Char(buf[i]);            // Print digits left-to-right
    }
}

/* Display a floating-point value with 1 decimal place (e.g., 29.5) */
void LCD_F32_1Dec(f32 val)
{
    u32 ipart, fpart;
    if (val < 0.0f) val = 0.0f;           // Clamp negative noise to 0.0
    ipart = (u32)val;                     // Whole integer part
    fpart = (u32)((val - ipart) * 10.0f); // First decimal digit
    LCD_U32(ipart);
    LCD_Char('.');
    LCD_Char(fpart + '0');
}

/* Move LCD cursor to row (1 or 2) and column (0 to 15) */
void LCD_SetCursor(u8 row, u8 col)
{
    LCD_Cmd((row == 1 ? LCD_LINE1_POS0 : LCD_LINE2_POS0) + col);
}

/* Initialize 16x2 LCD in 8-bit mode for LPC2148 */
void LCD_Init(void)
{
    PINSEL0 &= 0x0000FFFF;           // Force P0.8..P0.15 to GPIO mode
    PINSEL2 &= ~(1 << 3);            // Force P1.16..P1.31 to GPIO mode
    IODIR0  |= LCD_DATA_MASK;        // P0.8..P0.15 as Outputs
    IODIR1  |= LCD_RS | LCD_EN;      // P1.22 (RS) & P1.23 (EN) as Outputs
    IOCLR0   = LCD_DATA_MASK;        // Clear data pins
    IOCLR1   = LCD_RS | LCD_EN;      // Clear control pins

    delay_ms(50);                    // Wait >40ms after LCD power-on
    LCD_Cmd(0x30);                   // 8-bit wake-up step 1
    delay_ms(10);
    LCD_Cmd(0x30);                   // 8-bit wake-up step 2
    delay_ms(5);
    LCD_Cmd(0x30);                   // 8-bit wake-up step 3
    LCD_Cmd(LCD_8BIT_2LINE);         // 8-bit, 2 lines, 5x7 font
    LCD_Cmd(LCD_DISP_ON);            // Display ON, Cursor OFF
    LCD_Cmd(LCD_CLEAR);              // Clear display
    LCD_Cmd(LCD_ENTRY_INC);          // Auto-increment cursor right
}

