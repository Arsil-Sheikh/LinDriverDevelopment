/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

/********** Header Inclusion *************************************************/
#include "clocks.h"

/********** API's Implementation *********************************************/

void Clock_Init (void)
{
    CMU->CMU_OSCENCMD = 0x4U;                          /* Enable 24 MHz external oscilator */
    
    while((CMU->CMU_STATUS & 0x4U) == 0U);
    
    CMU->CMU_CMD = 0x2U;                               /* Select 24 MHz external oscilator */
    CMU->CMU_CTRL = (uint32_t)(((uint32_t)0x2U)<<14U); /* 24/3 = 8 MHz           (HFCLKDIV + 1)   */
    CMU->CMU_HFPERCLKDIV = (uint32_t)0x103U;           /* 8/512 = 15.625 KHz      (HFPERCLK enabled and divided by 512)  */
    
    CMU->CMU_HFPERCLKEN0 |= 0xFFFUL;                   /* Set clock for all the peripherals */

}