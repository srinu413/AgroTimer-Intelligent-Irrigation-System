//plcd.h
#include "ptypes.h"

/* HD44780 16x2 LCD Command Constants */
extern const u8 LCD_CLEAR;       // 0x01: Clear entire LCD display
extern const u8 LCD_HOME;        // 0x02: Return cursor to home position
extern const u8 LCD_ENTRY_INC;   // 0x06: Auto-increment cursor right
extern const u8 LCD_DISP_ON;     // 0x0C: Display ON, Cursor OFF
extern const u8 LCD_DISP_OFF;    // 0x08: Display OFF
extern const u8 LCD_CURSOR_ON;   // 0x0E: Display ON, Cursor ON
extern const u8 LCD_8BIT_2LINE;  // 0x38: 8-bit interface, 2 lines, 5x7 font
extern const u8 LCD_LINE1_POS0;  // 0x80: Row 1, Column 0 DDRAM address
extern const u8 LCD_LINE2_POS0;  // 0xC0: Row 2, Column 0 DDRAM address

/* LCD Driver Function Prototypes */
void LCD_Init(void);                  // Initialize 16x2 LCD in 8-bit mode
void LCD_Cmd(u8 cmd);                 // Send command byte to LCD
void LCD_Char(u8 dat);                // Send single ASCII character to LCD
void LCD_Str(const s8 *str);          // Send null-terminated string to LCD
void LCD_U32(u32 num);                // Print unsigned 32-bit integer on LCD
void LCD_F32_1Dec(f32 val);           // Print float with 1 decimal place on LCD
void LCD_SetCursor(u8 row, u8 col);   // Set cursor to row (1..2), col (0..15)
void LCD_Clear(void);                 // Clear LCD screen
