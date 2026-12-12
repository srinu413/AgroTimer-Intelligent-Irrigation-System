//pproject.h
#include "ptypes.h"

/* ============== GPIO & WATER PUMP ============== */
void GPIO_Init(void);                 // Configure Pump output & Switch inputs
void Pump_Set(u8 state);              // Turn pump ON (1) or OFF (0) safely
u8 Pump_GetState(void);               // Return pump status (1=ON, 0=OFF)
u8 Read_ModeSwitch(void);             // Read Mode switch (P0.18)
u8 Read_ManualSwitch(void);           // Read Manual switch (P0.19)

/* ============== 4x4 MATRIX KEYPAD ============== */
void Keypad_Init(void);               // Configure keypad rows & columns
u8 Keypad_GetKey(void);               // Scan keypad and return pressed key

/* ============== 10-BIT ADC SENSORS ============== */
void ADC_Init(void);                  // Enable AD0.1 (Soil) and AD0.2 (LM35)
u16 ADC_Read(u8 ch);                  // Read 10-bit raw ADC value (0-1023)
u8 Read_SoilMoisture(void);           // Convert AD0.1 into 0-100% moisture
f32 Read_Temperature(void);           // Convert AD0.2 into degrees Celsius

/* ============== INTERNAL RTC CLOCK ============== */
void RTC_Init(void);                  // Initialize RTC (VBAT keep + RESET 05:59:50)
u8 RTC_ValidateAndSetTime(u8 h, u8 m, u8 s);     // Validate & set HH:MM:SS
u8 RTC_ValidateAndSetDate(u8 d, u8 mo, u16 y);   // Validate & set DD/MM/YYYY

/* ============== TIMER0 RUNTIME COUNTER ============== */
extern volatile u32 sys_uptime_sec;   // Monotonic 1-second runtime counter
void Timer0_Init(void);               // Configure Timer0 for 1s IRQ tick

/* ============== EXTERNAL INTERRUPTS (EINT1 & EINT2) ============== */
extern volatile u8 config_req_flag;   // Flag set by SW3 (EINT1)
extern volatile u8 emergency_latched; // Latch flag set by SW4 (EINT2)
void ExtInt_Init(void);               // Configure EINT2 (Slot 0) & EINT1 (Slot 1)

/* ============== UART0 SERIAL LOGGING ============== */
void UART0_Init(void);                // Configure UART0 at 9600 baud, 8-N-1
void UART0_TxChar(u8 ch);             // Transmit single byte via UART0
void UART0_TxStr(const s8 *str);      // Transmit string via UART0
void UART0_TxU32(u32 num);            // Transmit unsigned integer via UART0
void UART0_Tx2Digit(u32 num);         // Transmit 2-digit zero-padded number
void UART0_LogTimestamp(void);        // Transmit "HH:MM:SS " RTC timestamp

/* ============== CONFIGURATION MENU ============== */
extern u8 dry_threshold;              // Start watering below this soil % (35-65)
extern u8 target_threshold;           // Stop watering at this soil % (35-65)
extern u8 sched1_h, sched1_m;         // Morning schedule (HH:MM)
extern u8 sched2_h, sched2_m;         // Evening schedule (HH:MM)
extern u16 max_pump_sec;              // Max allowed pump runtime (1-300s)
void Open_ConfigMenu(void);           // Run LCD + Keypad configuration menu

/* ============== IRRIGATION CONTROL LOGIC ============== */
extern u8 sched_unlocked;             // 0 = Wait OFF before schedule, 1 = Soil active
void Irrigation_Update(u8 soil, u8 manual_mode); // Execute AUTO/MANUAL & safety rules
u32 Pump_GetRunSec(void);             // Return live or last pump ON duration (sec)
u8 Pump_GetStartHour(void);           // Return RTC hour when pump turned ON
u8 Pump_GetStartMin(void);            // Return RTC minute when pump turned ON



