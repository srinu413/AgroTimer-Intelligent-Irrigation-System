
//puart.c
#include <LPC214x.h>
#include "ptypes.h"
#include "plcd.h"
#include "pproject.h"

/* Initialize UART0 at 9600 baud, 8-N-1 for 15 MHz PCLK (P0.0=TXD0, P0.1=RXD0) */
void UART0_Init(void)
{
    PINSEL0 = (PINSEL0 & ~0x0F) | 0x05; // P0.0 -> TXD0 (01), P0.1 -> RXD0 (01)
    U0LCR = 0x83;                       // 8-bit word, 1 stop bit, No parity, DLAB=1
    U0DLL = 97;                         // 15,000,000 / (16 * 9600) = 97.65 -> 97
    U0DLM = 0;
    U0LCR = 0x03;                       // Lock baud divisor (DLAB=0)
}

/* Transmit one byte over UART0 */
void UART0_TxChar(u8 ch)
{
    while (!(U0LSR & (1 << 5))); // Wait until THRE (Bit 5) indicates buffer empty
    U0THR = ch;                  // Write character to Transmit Holding Register
}

/* Transmit a null-terminated string over UART0 */
void UART0_TxStr(const s8 *str)
{
    while (*str)
    {
        UART0_TxChar((u8)*str++);
    }
}

/* Transmit a 2-digit zero-padded number (e.g., 05) */
void UART0_Tx2Digit(u32 num)
{
    UART0_TxChar((num / 10) + '0');
    UART0_TxChar((num % 10) + '0');
}

/* Transmit an unsigned 32-bit integer over UART0 */
void UART0_TxU32(u32 num)
{
    u8 buf[12];
    s32 i = 0;
    if (num == 0)
    {
        UART0_TxChar('0');
        return;
    }
    while (num > 0)
    {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    while (--i >= 0)
    {
        UART0_TxChar(buf[i]);
    }
}

/* Print current RTC time (HH:MM:SS ) at the start of every UART log line */
void UART0_LogTimestamp(void)
{
    UART0_Tx2Digit(HOUR); UART0_TxChar(':');
    UART0_Tx2Digit(MIN);  UART0_TxChar(':');
    UART0_Tx2Digit(SEC);  UART0_TxChar(' ');
}

