/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/
#include"nvic.h"

void Enable_Interrupts(void)
{
    __asm volatile ("cpsie i" : : : "memory");
    
}

void Disable_Interrupts(void)
{
    __asm volatile ("cpsid i" : : : "memory");
    
}

void Initiallize_InterruptController(void)
{
    /* Enables timer 0 interrupt */
    NVIC->ISER |= (0x1UL << 7UL);

    /* Enables usart 0 Tx interrupt */
    NVIC->ISER |= (0x1UL << 18UL);
   
    /* Enables usart 0 Rx interrupt */
    NVIC->ISER |= (0x1UL << 17UL);

}