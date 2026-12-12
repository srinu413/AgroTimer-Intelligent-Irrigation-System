
//pmenu.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

u8 dry_threshold    = 35;  // Start pump if soil moisture < 35%
u8 target_threshold = 65;  // Stop pump when soil moisture >= 65%
u8 sched1_h = 6,  sched1_m = 0;   // Morning schedule: 06:00
u8 sched2_h = 18, sched2_m = 0;   // Evening schedule: 18:00
u16 max_pump_sec    = 120; // Maximum continuous runtime: 120 seconds

/* Read multi-digit number from keypad (# = Confirm, * = Backspace 1 digit, D = Exit) */
static s32 Read_KeypadNumber(u8 max_digits, u8 exact_len, u8 row, u8 col)
{
    u32 val = 0;
    u8 cnt = 0, key;
    LCD_SetCursor(row, col);
    while (1)
    {
        if (emergency_latched) return -2; // Abort immediately on Emergency Stop
        key = Keypad_GetKey();
        if (key >= '0' && key <= '9' && cnt < max_digits)
        {
            val = (val * 10) + (key - '0');
            LCD_Char(key);
            cnt++;
        }
        else if (key == '*' && cnt > 0) // Backspace: delete 1 digit at a time
        {
            val /= 10;
            cnt--;
            LCD_SetCursor(row, col + cnt);
            LCD_Char(' ');
            LCD_SetCursor(row, col + cnt);
        }
        else if (key == '#') // Confirm entry
        {
            if (exact_len && cnt != max_digits) continue; // Require full digit count
            return (cnt > 0) ? (s32)val : -1;
        }
        else if (key == 'D') return -2; // Cancel and exit
    }
}

/* Interactive LCD + Keypad Configuration Menu (Re-prompts on invalid entry) */
void Open_ConfigMenu(void)
{
    u8 key;
    s32 v1, v2;
    while (!emergency_latched)
    {
        LCD_Clear();
        LCD_SetCursor(1, 0); LCD_Str((const s8 *)"1.RTC 2.SOIL");
        LCD_SetCursor(2, 0); LCD_Str((const s8 *)"3.SCHED 4.TIME");

        key = 0;
        while (!key && !emergency_latched) key = Keypad_GetKey();
        if (emergency_latched || key == 'D') break;

        if (key == '1') /* Option 1: Set RTC Time & Date (Re-asks on invalid!) */
        {
            while (!emergency_latched)
            {
                LCD_Clear();
                LCD_SetCursor(1, 0); LCD_Str((const s8 *)"SET TIME HHMMSS");
                LCD_SetCursor(2, 8); LCD_Str((const s8 *)"#=OK");
                v1 = Read_KeypadNumber(6, 1, 2, 0);
                if (v1 == -2) break; // User pressed 'D' to cancel

                if (v1 >= 0 && RTC_ValidateAndSetTime((u8)(v1 / 10000), (u8)((v1 / 100) % 100), (u8)(v1 % 100)))
                {
                    sched_unlocked = 0; // Wait OFF until next schedule time arrives
                    while (!emergency_latched)
                    {
                        LCD_Clear();
                        LCD_SetCursor(1, 0); LCD_Str((const s8 *)"SET DATE DDMMYY");
                        LCD_SetCursor(2, 8); LCD_Str((const s8 *)"#=OK");
                        v2 = Read_KeypadNumber(6, 1, 2, 0);
                        if (v2 == -2) break; // User pressed 'D' to cancel

                        if (v2 >= 0 && RTC_ValidateAndSetDate((u8)(v2 / 10000), (u8)((v2 / 100) % 100), (u16)(2000 + (v2 % 100))))
                        {
                            UART0_TxStr((const s8 *)"RTC UPDATED\r\n");
                            break; // Valid date saved -> Exit date loop
                        }
                        LCD_Clear();
                        LCD_Str((const s8 *)"INVALID DATE!");
                        delay_ms(1000); // Loops back and asks SET DATE DDMMYY again
                    }
                    break; // Done with Option 1 -> Return to Main Menu
                }
                LCD_Clear();
                LCD_Str((const s8 *)"INVALID TIME!");
                delay_ms(1000); // Loops back and asks SET TIME HHMMSS again
            }
        }
        else if (key == '2') /* Option 2: Set Dry & Target Soil Moisture (35-65%) */
        {
            while (!emergency_latched)
            {
                LCD_Clear();
                LCD_SetCursor(1, 0); LCD_Str((const s8 *)"SET DRY (35-65)");
                LCD_SetCursor(2, 5); LCD_Str((const s8 *)"% #=OK");
                v1 = Read_KeypadNumber(2, 0, 2, 0);
                if (v1 == -2) break;

                if (v1 >= 35 && v1 <= 65)
                {
                    while (!emergency_latched)
                    {
                        LCD_Clear();
                        LCD_SetCursor(1, 0); LCD_Str((const s8 *)"SET STOP(35-65)");
                        LCD_SetCursor(2, 5); LCD_Str((const s8 *)"% #=OK");
                        v2 = Read_KeypadNumber(2, 0, 2, 0);
                        if (v2 == -2) break;

                        if (v2 >= 35 && v2 <= 65 && v2 > v1)
                        {
                            dry_threshold = (u8)v1;
                            target_threshold = (u8)v2;
                            break;
                        }
                        LCD_Clear();
                        LCD_Str((const s8 *)"INVALID LIMIT!");
                        delay_ms(1000); // Loops back and asks SET STOP (35-65) again
                    }
                    break;
                }
                LCD_Clear();
                LCD_Str((const s8 *)"INVALID LIMIT!");
                delay_ms(1000); // Loops back and asks SET DRY (35-65) again
            }
        }
        else if (key == '3') /* Option 3: Set Morning & Evening Schedules (HHMM) */
        {
            while (!emergency_latched)
            {
                LCD_Clear();
                LCD_SetCursor(1, 0); LCD_Str((const s8 *)"SCHED1 HHMM");
                LCD_SetCursor(2, 6); LCD_Str((const s8 *)"#=OK");
                v1 = Read_KeypadNumber(4, 1, 2, 0);
                if (v1 == -2) break;

                if (v1 >= 0 && (v1 / 100) < 24 && (v1 % 100) < 60)
                {
                    sched1_h = (u8)(v1 / 100);
                    sched1_m = (u8)(v1 % 100);
                    sched_unlocked = 0; // Wait OFF until new schedule arrives

                    while (!emergency_latched)
                    {
                        LCD_Clear();
                        LCD_SetCursor(1, 0); LCD_Str((const s8 *)"SCHED2 HHMM");
                        LCD_SetCursor(2, 6); LCD_Str((const s8 *)"#=OK");
                        v2 = Read_KeypadNumber(4, 1, 2, 0);
                        if (v2 == -2) break;

                        if (v2 >= 0 && (v2 / 100) < 24 && (v2 % 100) < 60)
                        {
                            sched2_h = (u8)(v2 / 100);
                            sched2_m = (u8)(v2 % 100);
                            break;
                        }
                        LCD_Clear();
                        LCD_Str((const s8 *)"INVALID SCHED2!");
                        delay_ms(1000); // Loops back and asks SCHED2 HHMM again
                    }
                    break;
                }
                LCD_Clear();
                LCD_Str((const s8 *)"INVALID SCHED1!");
                delay_ms(1000); // Loops back and asks SCHED1 HHMM again
            }
        }
        else if (key == '4') /* Option 4: Set Maximum Pump Runtime (1-300s) */
        {
            while (!emergency_latched)
            {
                LCD_Clear();
                LCD_SetCursor(1, 0); LCD_Str((const s8 *)"MAX RUN (1-300s)");
                LCD_SetCursor(2, 5); LCD_Str((const s8 *)"s #=OK");
                v1 = Read_KeypadNumber(3, 0, 2, 0);
                if (v1 == -2) break;

                if (v1 >= 1 && v1 <= 300)
                {
                    max_pump_sec = (u16)v1;
                    break;
                }
                LCD_Clear();
                LCD_Str((const s8 *)"INVALID TIME!");
                delay_ms(1000); // Loops back and asks MAX RUN again
            }
        }
    }
    EXTINT = (1 << 2); // Clear any pending EINT2 bounce before exiting menu
    UART0_TxStr((const s8 *)"CONFIG EXIT | STANDBY\r\n");
}

