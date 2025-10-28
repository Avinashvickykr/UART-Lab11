#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "uart_ee627.h"

static void delay_ms(uint32_t ms)
{
    /* crude delay for ~16 MHz sysclk */
    volatile uint32_t count;
    while (ms--)
    {
        count = 16000/3;
        while (count--) { __asm(" nop"); }
    }
}

int main(void)
{
    /* DEFAULT CLOCK ASSUMPTION:
       LaunchPad powers up at 16 MHz PIOSC (no PLL).
       If you run 80 MHz PLL elsewhere, change to 80000000 below. */
    const uint32_t SYSCLK_HZ = 16000000u;
    const uint32_t BAUD      = 9600u;

    UART_setup(SYSCLK_HZ, BAUD);  /* uses UART2 on PD6/PD7 */

    /* (optional) heartbeat LED on PF1 so you know it’s running */
    SYSCTL_RCGCGPIO_R |= (1u << 5);          /* GPIOF clock */
    (void)SYSCTL_RCGCGPIO_R;
    GPIO_PORTF_DIR_R  |= (1u << 1);
    GPIO_PORTF_DEN_R  |= (1u << 1);

    const uint8_t test_byte = 0x44;  /* change to 0xAA if required */

    while (1)
    {
        UART_send(test_byte);
        GPIO_PORTF_DATA_R ^= (1u << 1);  /* toggle red LED */
        delay_ms(100);
    }
}
