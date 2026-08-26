/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

#ifndef _TIMER_H_
#define _TIMER_H_

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned long      uint32_t;
typedef unsigned long long uint64_t;

/********** Header Inclusion *************************************************/

/********** Data Types *******************************************************/

typedef struct timer_tag
{
    volatile uint32_t CTRL;
    volatile uint32_t CMD;
    volatile uint32_t STATUS;
    volatile uint32_t IEN;
    volatile uint32_t IF;
    volatile uint32_t IFS;
    volatile uint32_t IFC;
    volatile uint32_t TOP;
    volatile uint32_t TOPB;
    volatile uint32_t CNT;
    volatile uint32_t ROUTE;
    volatile uint32_t CC0_CTRL;
    volatile uint32_t CC0_CCV;
    volatile uint32_t CC0_CCVP;
    volatile uint32_t CC0_CCVB;
    volatile uint32_t CC1_CTRL;
    volatile uint32_t CC1_CCV;
    volatile uint32_t CC1_CCVP;
    volatile uint32_t CC1_CCVB;
    volatile uint32_t CC2_CTRL;
    volatile uint32_t CC2_CCV;
    volatile uint32_t CC2_CCVP;
    volatile uint32_t CC2_CCVB;
    volatile uint32_t DTCTRL;
    volatile uint32_t DTTIME;
    volatile uint32_t DTFC;
    volatile uint32_t DTOGEN;
    volatile uint32_t DTFAULT;
    volatile uint32_t DTFAULTC;
    volatile uint32_t DTLOCK;

} timer_type;

typedef enum
{
    UP_COUNT_MODE = 0,
    DOWN_COUNT_MODE,
    UP_DOWN_COUNT_MODE,
    QUADRATURE_DECODER_MODE,
    INVALID_COUNTER_MODE

} timer_mode_type;

typedef enum
{
       DIV_1_PRESCALER = 0,                                                            
       DIV_2_PRESCALER,    
       DIV_4_PRESCALER,   
       DIV_8_PRESCALER,  
       DIV_16_PRESCALER, 
       DIV_32_PRESCALER,   
       DIV_64_PRESCALER,   
       DIV_128_PRESCALER,  
       DIV_256_PRESCALER,  
       DIV_512_PRESCALER,  
       DIV_1024_PRESCALER,
       INVALID_PRESCALER_DIV 
} prescaler_div_type;

typedef enum
{
    TIMER_OFF = 0,
    TIMER_ON,
    INVALID_TIMER_STATE_INPUT
} timer_state_type;


typedef enum
{
    TIMER_NO_ERROR = 0,
    INVALID_TIMER_COUNTER_MODE_ERROR,
    TIMER_INVALID_PRESCALER_DIV_ERROR,
    TIMER_INVALID_TOP_VALUE_ERROR

} timer_error_type;

typedef struct timer_config_tag
{
    timer_mode_type mode;
    prescaler_div_type prescalerDiv;
    timer_state_type state;
    uint32_t timerTopValue;

} timer_config_type;


#define TIMER_0      ((timer_type*)(0x40010000UL))
#define TIMER_1      ((timer_type*)(0x40010400UL))
#define TIMER_2      ((timer_type*)(0x40010800UL))

#define UP_COUNT_MODE_MASK                                                           (0x0UL <<  0UL)
#define DOWN_COUNT_MODE_MASK                                                         (0x1UL <<  0UL)
#define UP_DOWN_COUNT_MODE_MASK                                                      (0x2UL <<  0UL)
#define QUADRATURE_DECODER_MODE_MASK                                                 (0x3UL <<  0UL)
     
#define TIMER_DEBUG_MODE_ON_MASK                                                     (0x1UL <<  6UL)
     
#define TIMER_CLOCK_SET_MASK                                                         (0x3UL << 16UL)

#define DIV_1_PRESCALER_MASK                                                         (0x0UL << 24UL)                                                         
#define DIV_2_PRESCALER_MASK                                                         (0x1UL << 24UL)
#define DIV_4_PRESCALER_MASK                                                         (0x2UL << 24UL)
#define DIV_8_PRESCALER_MASK                                                         (0x3UL << 24UL)
#define DIV_16_PRESCALER_MASK                                                        (0x4UL << 24UL)
#define DIV_32_PRESCALER_MASK                                                        (0x5UL << 24UL)
#define DIV_64_PRESCALER_MASK                                                        (0x6UL << 24UL)
#define DIV_128_PRESCALER_MASK                                                       (0x7UL << 24UL)
#define DIV_256_PRESCALER_MASK                                                       (0x8UL << 24UL)
#define DIV_512_PRESCALER_MASK                                                       (0x9UL << 24UL)
#define DIV_1024_PRESCALER_MASK                                                      (0xAUL << 24UL)
#define TIMER_PRESCALE_CLEAR_BITS_MASK                                               (0xFUL << 24UL)

#define TIMER_START_MASK                                                             (0x1UL << 0UL)
#define TIMER_STOP_MASK                                                              (0x1UL << 1UL)
#define TIMER_START_STOP_CLEAR_MASK                                                  (0x3UL << 0UL)

#define TIMER_MAX_LIMIT                                                              (0xFFFFUL << 0UL)

#define TIMER_TOP_VALUE                                                              (15625UL << 0UL) 

#define TIMER_OVERFLOW_INTERRUPT_ENABLE_MASK                                         (0x1UL << 0UL)
#define TIMER_OVERFLOW_INTERRUPT_SET_FLAG_MASK                                       (0x1UL << 0UL)

#define TIMER_OVERFLOW_INTERRUPT_CLEAR_FLAG                                          (0x1UL << 0UL)           
#define TIMER_UNDERFLOW_INTERRUPT_CLEAR_FLAG                                         (0x1UL << 1UL)

extern timer_error_type Timer_Init (timer_type * const timer, timer_config_type *timer_cfg);
extern timer_error_type Timer_SetMode (timer_type * const timer, timer_config_type *timer_cfg);
extern timer_error_type Timer_SetState (timer_type * const timer, timer_config_type *timer_cfg);
extern timer_error_type Timer_SetTopValue (timer_type * const timer, timer_config_type *timer_cfg);
extern timer_error_type Timer_InterruptEnable (timer_type * const timer);
extern timer_error_type Timer_ClearInterruptFlag (timer_type * const timer, timer_config_type * const timer_cfg);

extern void Timer_1_Isr(void);

#endif