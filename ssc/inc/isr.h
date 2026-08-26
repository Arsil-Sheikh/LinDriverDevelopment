/******************************************************************************
* FILENAME : isr.h 
* DESCRIPTION : This file contains the prototyes of all isrs.
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

#ifndef _ISR_H_
#define _ISR_H_

/******************************************************************************
 *                            FUNCTION-PROTOTYPES
 * ****************************************************************************/
extern void Timer_1_Isr(void);
extern void Usart_0_Tx_Isr(void);
extern void Usart_0_Rx_Isr(void);


#endif /* End of _ISR_H_ */