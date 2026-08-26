/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

/********** Header Inclusion *************************************************/
#include "gpio.h"
#include "clocks.h"
#include "timer.h"
#include "isr.h"

void IRQ_Timer_1(void)
{
    Timer_1_Isr();
}

void IRQ_Usart_0_Tx(void)
{
    Usart_0_Tx_Isr();
}

void IRQ_Usart_0_Rx(void)
{
    Usart_0_Rx_Isr();
}
