/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

#ifndef _NVIC_H_
#define _NVIC_H_

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned long      uint32_t;
typedef unsigned long long uint64_t;

/********** Header Inclusion *************************************************/

/********** Data Types *******************************************************/

typedef struct Nvic_tag
{
    volatile uint32_t ISER;
} Nvic_type;
#define NVIC                                           ((volatile Nvic_type*)(0xE000E100UL))

extern void Enable_Interrupts(void);
extern void Disable_Interrupts(void);
extern void Initiallize_InterruptController(void);
extern void IRQ_Timer_1(void);


#endif