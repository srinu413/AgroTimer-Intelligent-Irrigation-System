
//pirrigation.c
#include <LPC214x.h>
#include "ptypes.h"
#include "pdelay.h"
#include "plcd.h"
#include "pproject.h"

u8 sched_unlocked = 0;         // 0 = Wait OFF before schedule, 1 = Schedule reached (Soil active)
static u32 pump_start_sec = 0; // Stopwatch timestamp when pump started
static u32 last_run_sec   = 0; // Preserves pump ON duration (sec) even after pump stops
static u8  pump_on_hour   = 0; // RTC hour when pump turned ON
static u8  pump_on_min    = 0; // RTC minute when pump turned ON
static u8  prev_man_sw    = 2; // Uninitialized switch state marker

/* Return live pump ON seconds while running, or frozen duration after stop/emergency */
u32 Pump_GetRunSec(void)
{
    if (Pump_GetState())
    {
        last_run_sec = sys_uptime_sec - pump_start_sec;
    }
    return last_run_sec;
}

/* Return RTC hour when pump was turned ON */
u8 Pump_GetStartHour(void)
{
    return pump_on_hour;
}

/* Return RTC minute when pump was turned ON */
u8 Pump_GetStartMin(void)
{
    return pump_on_min;
}

/* Execute Safety Timeout, Schedule-Triggered Soil Hysteresis, or MANUAL Watering */
void Irrigation_Update(u8 soil, u8 manual_mode)
{
    u8 curr_man_sw = Read_ManualSwitch();
    if (prev_man_sw == 2) prev_man_sw = curr_man_sw; // Capture idle state on first call

    /* 1. Safety Runtime Timeout Check (Enforced in both AUTO & MANUAL modes) */
    if (Pump_GetState() && (sys_uptime_sec - pump_start_sec >= max_pump_sec))
    {
        last_run_sec = sys_uptime_sec - pump_start_sec;
        Pump_Set(0);
        sched_unlocked = 0; // Safety cutoff: stay OFF until next schedule
        UART0_LogTimestamp();
        UART0_TxStr((const s8 *)"MAX RUNTIME TIMEOUT | RUN=");
        UART0_TxU32(last_run_sec);
        UART0_TxStr((const s8 *)"s | PUMP=OFF\r\n");
    }

    /* 2. Operating Mode Selection */
    if (!manual_mode) /* AUTO MODE */
    {
        u8 sched_match = ((SEC <= 1) &&
                          ((HOUR == sched1_h && MIN == sched1_m) ||
                           (HOUR == sched2_h && MIN == sched2_m)));

        prev_man_sw = curr_man_sw; // Keep manual switch state synced while in AUTO

        /* Unlock soil-based watering the exact second SCHED1 (06:00) or SCHED2 (18:00) arrives */
        if (sched_match)
        {
            sched_unlocked = 1;
        }

        if (!sched_unlocked)
        {
            /* Before schedule or after 120s safety timeout: Keep Pump OFF */
            if (Pump_GetState())
            {
                last_run_sec = sys_uptime_sec - pump_start_sec;
                Pump_Set(0);
                UART0_LogTimestamp();
                UART0_TxStr((const s8 *)"WAITING SCHEDULE | RUN=");
                UART0_TxU32(last_run_sec);
                UART0_TxStr((const s8 *)"s | PUMP=OFF\r\n");
            }
        }
        else
        {
            /* Schedule reached (06:00+, 18:00+, or custom): Soil < dry -> ON, Soil >= target -> OFF */
            if (!Pump_GetState() && (soil < dry_threshold))
            {
                Pump_Set(1);
                pump_start_sec = sys_uptime_sec;
                last_run_sec   = 0;
                pump_on_hour   = (u8)HOUR;
                pump_on_min    = (u8)MIN;
                UART0_LogTimestamp();
                UART0_TxStr((const s8 *)"SCHED ACTIVE | SOIL DRY | PUMP=ON\r\n");
            }
            else if (Pump_GetState() && (soil >= target_threshold))
            {
                last_run_sec = sys_uptime_sec - pump_start_sec;
                Pump_Set(0);
                sched_unlocked = 0; // Watering cycle complete: stay OFF & ignore soil until next schedule
                UART0_LogTimestamp();
                UART0_TxStr((const s8 *)"TARGET REACHED | RUN=");
                UART0_TxU32(last_run_sec);
                UART0_TxStr((const s8 *)"s | PUMP=OFF\r\n");
            }

        }
    }
    else /* MANUAL MODE: Active-low press (1 -> 0) on P0.19 toggles Pump ON/OFF */
    {
        if (prev_man_sw == 1 && curr_man_sw == 0)
        {
            delay_ms(30); // 30ms switch debounce
            if (Read_ManualSwitch() == 0)
            {
                if (!Pump_GetState())
                {
                    Pump_Set(1);
                    pump_start_sec = sys_uptime_sec;
                    last_run_sec   = 0;
                    pump_on_hour   = (u8)HOUR;
                    pump_on_min    = (u8)MIN;
                    UART0_LogTimestamp();
                    UART0_TxStr((const s8 *)"MANUAL START | PUMP=ON\r\n");
                }
                else
                {
                    last_run_sec = sys_uptime_sec - pump_start_sec;
                    Pump_Set(0);
                    UART0_LogTimestamp();
                    UART0_TxStr((const s8 *)"MANUAL STOP | RUN=");
                    UART0_TxU32(last_run_sec);
                    UART0_TxStr((const s8 *)"s | PUMP=OFF\r\n");
                }
            }
        }
        prev_man_sw = curr_man_sw;
    }
}

