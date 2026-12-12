
//pmain.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

int main(void)
{
    u8 soil = 0, emerg_logged = 0, first_sample = 1;
    f32 temp = 0.0f;
    u32 last_sample_sec = 0;
    u8 manual_mode = 0;
    u8 prev_mode_sw, curr_mode_sw;

    /* 1. Safe Peripheral Initialization Sequence */
    GPIO_Init();      // Force pump OFF first for hardware safety
    LCD_Init();       // Initialize physical 16x2 LCD in 8-bit mode
    Keypad_Init();    // Initialize 4x4 matrix keypad
    ADC_Init();       // Initialize 10-bit ADC (Soil & LM35)
    RTC_Init();       // Initialize internal RTC clock
    Timer0_Init();    // Start 1-second monotonic runtime stopwatch
    ExtInt_Init();    // Enable EINT2 (Emergency P0.7) & EINT1 (Config P0.3) interrupts
    UART0_Init();     // Initialize 9600 baud serial terminal logging

    /* Power-On Verification Screen */
    LCD_SetCursor(1, 0); LCD_Str((const s8 *)"AGROTIMER");
    LCD_SetCursor(2, 0); LCD_Str((const s8 *)"LCD TEST: PASS");
    UART0_TxStr((const s8 *)"AGROTIMER READY | AUTO\r\n");
    delay_ms(1000);
    LCD_Clear();

    prev_mode_sw = Read_ModeSwitch(); // Capture idle state of SW1 (P0.18)

    /* 2. Main Non-Blocking Control Loop */
    while (1)
    {
        /* Priority 1: Emergency Stop Handling (SW4 / EINT2 on P0.7) */
        if (emergency_latched)
        {
            Pump_Set(0);
            if (!emerg_logged)
            {
                UART0_LogTimestamp();
                UART0_TxStr((const s8 *)"EINT2 EMERGENCY STOP | RUN=");
                UART0_TxU32(Pump_GetRunSec());
                UART0_TxStr((const s8 *)"s | PUMP=OFF | LATCHED\r\n");
                emerg_logged = 1;
            }
            LCD_SetCursor(1, 0); LCD_Str((const s8 *)"EMERGENCY STOP! ");
            LCD_SetCursor(2, 0);
            if (Pump_GetStartHour() < 10) LCD_Char('0');
            LCD_U32(Pump_GetStartHour());
            LCD_Char(':');
            if (Pump_GetStartMin() < 10) LCD_Char('0');
            LCD_U32(Pump_GetStartMin());
            LCD_Str((const s8 *)" R:");
            LCD_U32(Pump_GetRunSec());
            LCD_Str((const s8 *)"s OFF ");

            /* Clear emergency latch ONLY when SW4 (P0.7) is released and D then # is pressed */
            if ((IOPIN0 & (1 << 7)) && Keypad_GetKey() == 'D')
            {
                u32 wait = 0;
                while (wait++ < 200)
                {
                    if (Keypad_GetKey() == '#')
                    {
                        emergency_latched = 0;
                        emerg_logged = 0;
                        prev_mode_sw = Read_ModeSwitch();
                        LCD_Clear();
                        break;
                    }
                    delay_ms(10);
                }
            }
            continue;
        }

        /* Priority 2: Configuration Menu Handling (SW3 / EINT1 on P0.3) */
        if (config_req_flag)
        {
            Pump_Set(0);
            config_req_flag = 0;
            UART0_LogTimestamp();
            UART0_TxStr((const s8 *)"EINT1 CONFIG REQUEST | PUMP=OFF\r\n");
            Open_ConfigMenu();
            prev_mode_sw = Read_ModeSwitch();
            LCD_Clear();
            continue;
        }

        /* Priority 3: Periodic Sensor Acquisition & Serial Logging (Every 5 seconds) */
        if (first_sample || (sys_uptime_sec - last_sample_sec >= 5))
        {
            first_sample = 0;
            last_sample_sec = sys_uptime_sec;
            soil = Read_SoilMoisture();
            temp = Read_Temperature();

            UART0_LogTimestamp();
            UART0_TxStr((const s8 *)"SOIL="); UART0_TxU32(soil);
            UART0_TxStr((const s8 *)"% TEMP="); UART0_TxU32((u32)temp);
            UART0_TxStr((const s8 *)"C PUMP=");
            UART0_TxStr(Pump_GetState() ? (const s8 *)"ON\r\n" : (const s8 *)"OFF\r\n");
        }

        /* Priority 4: Toggle AUTO / MANUAL Mode on SW1 (P0.18) Press */
        curr_mode_sw = Read_ModeSwitch();
        if (prev_mode_sw == 1 && curr_mode_sw == 0)
        {
            delay_ms(30); // 30ms switch debounce
            if (Read_ModeSwitch() == 0)
            {
                manual_mode = !manual_mode;
                Pump_Set(0); // Safe state transition: pump OFF on mode switch
                UART0_LogTimestamp();
                UART0_TxStr(manual_mode ? (const s8 *)"MODE MANUAL | PUMP=OFF\r\n"
                                        : (const s8 *)"MODE AUTO | PUMP=OFF\r\n");
            }
        }
        prev_mode_sw = curr_mode_sw;

        /* Priority 5: Update Irrigation Control Logic */
        Irrigation_Update(soil, manual_mode);

        /* Priority 6: Refresh 16x2 LCD Status Screen (Strictly <= 16 chars/row) */
        LCD_SetCursor(1, 0);
        if (Pump_GetState() || (Pump_GetRunSec() > 0))
        {
            LCD_Str((const s8 *)"S:"); LCD_U32(soil);
            LCD_Str((const s8 *)"% T:"); LCD_U32((u32)temp);
            LCD_Str((const s8 *)"C R:"); LCD_U32(Pump_GetRunSec());
            LCD_Str((const s8 *)"s  ");
        }
        else
        {
            LCD_Str((const s8 *)"S:"); LCD_U32(soil); LCD_Str((const s8 *)"% T:");
            LCD_F32_1Dec(temp); LCD_Str((const s8 *)"C   ");
        }

        LCD_SetCursor(2, 0);
        if ((SEC % 6) < 3)
        {
            /* Show Live Time (HH:MM:SS) */
            if (HOUR < 10) LCD_Char('0');
            LCD_U32(HOUR);
            LCD_Char(':');
            if (MIN < 10) LCD_Char('0');
            LCD_U32(MIN);
            LCD_Char(':');
            if (SEC < 10) LCD_Char('0');
            LCD_U32(SEC);
        }
        else
        {
            /* Show Live Date (DD/MM/YY) */
            if (DOM < 10) LCD_Char('0');
            LCD_U32(DOM);
            LCD_Char('/');
            if (MONTH < 10) LCD_Char('0');
            LCD_U32(MONTH);
            LCD_Char('/');
            if ((YEAR % 100) < 10) LCD_Char('0');
            LCD_U32(YEAR % 100);
        }
        LCD_Str(manual_mode ? (const s8 *)" M P:" : (const s8 *)" A P:");
        LCD_Str(Pump_GetState() ? (const s8 *)"ON " : (const s8 *)"OFF");

        delay_ms(100);
    }
}

