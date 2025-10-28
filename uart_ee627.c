#include "tm4c123gh6pm.h"
#include "uart_ee627.h"

void UART_setup(uint32_t sysclk_hz, uint32_t baud)
{
    /* 1) Enable clocks: UART2 and GPIOD */
    SYSCTL_RCGCUART_R |= (1u << 2);  /* UART2 */
    SYSCTL_RCGCGPIO_R |= (1u << 3);  /* GPIOD */
    (void)SYSCTL_RCGCUART_R;         /* allow clocks to start */
    (void)SYSCTL_RCGCGPIO_R;

    /* 2) PD7 is locked by default (NMI). Unlock and commit PD7 changes. */
    GPIO_PORTD_LOCK_R = 0x4C4F434B;          /* unlock key */
    GPIO_PORTD_CR_R  |= (1u << 7);           /* allow PD7 config */

    /* 3) Set PD6, PD7 to UART function */
    GPIO_PORTD_AFSEL_R |= (1u << 6) | (1u << 7);
    GPIO_PORTD_DEN_R   |= (1u << 6) | (1u << 7);
    /* PCTL: PD7 = U2TX (0x1), PD6 = U2RX (0x1) -> bits [31:24] = 0x11 */
    GPIO_PORTD_PCTL_R = (GPIO_PORTD_PCTL_R & ~0xFF000000u) | 0x11000000u;
    GPIO_PORTD_AMSEL_R &= ~((1u << 6) | (1u << 7));  /* digital only */

    /* 4) Disable UART2 while configuring */
    UART2_CTL_R &= ~(1u << 0);  /* UARTEN = 0 */

    /* 5) Clock source = system clock (UARTCC=0) */
    UART2_CC_R = 0x0;

    /* 6) Baud rate divisors
         BRD = SysClk / (16*baud)
         IBRD = int(BRD), FBRD = round((BRD - IBRD)*64)
       Use 64x scaled math to keep precision.
    */
    uint64_t brd_times_64 = ((uint64_t)sysclk_hz << 6) / (16u * baud);
    uint32_t ibrd = (uint32_t)(brd_times_64 >> 6);
    uint32_t fbrd = (uint32_t)(brd_times_64 - ((uint64_t)ibrd << 6));

    UART2_IBRD_R = ibrd;
    UART2_FBRD_R = fbrd;

    /* 7) 8-N-1, FIFOs disabled (set FEN if you want FIFOs) */
    UART2_LCRH_R = (0x3u << 5);  /* WLEN=11 -> 8 bits */

    /* 8) Enable TX, RX and UART */
    UART2_CTL_R = (1u << 0) | (1u << 8) | (1u << 9);  /* UARTEN|TXE|RXE */
}

void UART_send(uint8_t b)
{
    /* wait while TX FIFO full (or holding reg busy if FIFO disabled) */
    while (UART2_FR_R & (1u << 5)) { }  /* TXFF */
    UART2_DR_R = b;
}
