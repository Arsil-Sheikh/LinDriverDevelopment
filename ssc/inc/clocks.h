/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

#ifndef _CLOCKS_H_
#define _CLOCKS_H_

/********** Header Inclusion *************************************************/

/********** Data Types *******************************************************/

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned long      uint32_t;
typedef unsigned long long uint64_t;

typedef struct gpio_clock_tag
{
    volatile uint32_t CMU_CTRL;
    volatile uint32_t CMU_HFCORECLKDIV;
    volatile uint32_t CMU_HFPERCLKDIV;
    volatile uint32_t CMU_HFRCOCTRL;
    volatile uint32_t CMU_LFRCOCTRL;
    volatile uint32_t CMU_AUXHFRCOCTRL;
    volatile uint32_t CMU_CALCTRL;
    volatile uint32_t CMU_CALCNT;
    volatile uint32_t CMU_OSCENCMD;
    volatile uint32_t CMU_CMD;
    volatile uint32_t CMU_LFCLKSEL;
    volatile uint32_t CMU_STATUS;
    volatile uint32_t CMU_IF;
    volatile uint32_t CMU_IFS;
    volatile uint32_t CMU_IFC;
    volatile uint32_t CMU_IEN;
    volatile uint32_t CMU_HFCORECLKEN0;
    volatile uint32_t CMU_HFPERCLKEN0;
    volatile uint32_t CMU_SYNCBUSY;
    volatile uint32_t CMU_FREEZE;
    volatile uint32_t CMU_LFACLKEN0;
    volatile uint32_t CMU_LFBCLKEN0;
    volatile uint32_t CMU_LFCCLKEN0;
    volatile uint32_t CMU_LFAPRESC0;
    volatile uint32_t CMU_LFBPRESC0;
    volatile uint32_t CMU_PCNTCTRL;
    volatile uint32_t CMU_ROUTE;
    volatile uint32_t CMU_LOCK;
    volatile uint32_t CMU_USBCRCTRL;
    volatile uint32_t CMU_USHFRCOCTRL;
    volatile uint32_t CMU_USHFRCOTUNE;
    volatile uint32_t CMU_USHFRCOCONF;

} gpio_clock_type;

#define CMU   ((volatile gpio_clock_type *) (0x400C8000U))

extern void Clock_Init (void);

#endif