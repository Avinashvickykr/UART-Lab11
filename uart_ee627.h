#ifndef UART_EE627_H_
#define UART_EE627_H_

#include <stdint.h>

/* Initialize UART2 on PD6(RX)/PD7(TX) for 8-N-1 at given baud.
   Pass your system clock in Hz (e.g., 16000000 or 80000000). */
void UART_setup(uint32_t sysclk_hz, uint32_t baud);

/* Blocking send of one byte on UART2. */
void UART_send(uint8_t b);

#endif
