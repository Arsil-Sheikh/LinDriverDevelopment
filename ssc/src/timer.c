/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

/********** Header Inclusion *************************************************/
#include "timer.h"

/********** API's Implementation *********************************************/

timer_error_type Timer_SetMode (timer_type * const timer, timer_config_type * const timer_cfg)
{
    if(timer_cfg->mode < INVALID_COUNTER_MODE)
    {
        /*Cleared first two bits of mode in timer*/
        timer->CTRL &= ~(QUADRATURE_DECODER_MODE_MASK);

        switch(timer_cfg->mode)
        {
            case UP_COUNT_MODE:
                timer->CTRL |= UP_COUNT_MODE_MASK;
                break;
            case DOWN_COUNT_MODE:
                timer->CTRL |= DOWN_COUNT_MODE_MASK;
                break;
            case UP_DOWN_COUNT_MODE:
                timer->CTRL |= UP_DOWN_COUNT_MODE_MASK;
                break;
            case QUADRATURE_DECODER_MODE:
                timer->CTRL |= QUADRATURE_DECODER_MODE_MASK;
                break;
            default:
                /*Empty*/
                break;
        }

        return TIMER_NO_ERROR;
    }
    else
    {
        return INVALID_TIMER_COUNTER_MODE_ERROR;
    }
}

static timer_error_type SetTimerClock( timer_type  * const timer)
{

    /*Set timer clock as  prescaled HFPERCLK*/
    timer->CTRL &= ~(TIMER_CLOCK_SET_MASK);

    return TIMER_NO_ERROR;
}

static timer_error_type SetPrescalerOfClock( timer_type * const timer, timer_config_type * const timer_cfg)
{
    if(timer_cfg->prescalerDiv < INVALID_PRESCALER_DIV)
    {
        /*cleared four bits of prescaler in ctrl register*/
        timer->CTRL &= ~(TIMER_PRESCALE_CLEAR_BITS_MASK);

        switch(timer_cfg->prescalerDiv)
        {
            case DIV_1_PRESCALER:
                timer->CTRL |= (DIV_1_PRESCALER_MASK);
                break;
            case DIV_2_PRESCALER:
                timer->CTRL |= (DIV_2_PRESCALER_MASK);
                break;
            case DIV_4_PRESCALER:
                timer->CTRL |= (DIV_4_PRESCALER_MASK);
                break;
            case DIV_8_PRESCALER:
                timer->CTRL |= (DIV_8_PRESCALER_MASK);
                break;
            case DIV_16_PRESCALER:
                timer->CTRL |= (DIV_16_PRESCALER_MASK);
                break;
            case DIV_32_PRESCALER:
                timer->CTRL |= (DIV_32_PRESCALER_MASK);
                break;
            case DIV_64_PRESCALER:
                timer->CTRL |= (DIV_64_PRESCALER_MASK);
                break;
            case DIV_128_PRESCALER:
                timer->CTRL |= (DIV_128_PRESCALER_MASK);
                break;
            case DIV_256_PRESCALER:
                timer->CTRL |= (DIV_256_PRESCALER_MASK);
                break;
            case DIV_512_PRESCALER:
                timer->CTRL |= (DIV_512_PRESCALER_MASK);
                break;
            case DIV_1024_PRESCALER:
                timer->CTRL |= (DIV_1024_PRESCALER_MASK);
                break;
            default:
                /*Empty*/
                break;
        }

        return TIMER_NO_ERROR;
    }
    
    else
    {
        return TIMER_INVALID_PRESCALER_DIV_ERROR;
    }
}

timer_error_type Timer_SetState (timer_type * const timer, timer_config_type * const timer_cfg)
{
    timer_error_type ret = TIMER_NO_ERROR;

    if (timer_cfg->state < INVALID_TIMER_STATE_INPUT)
    {
        /*cleared the timer start and stop bits*/
        timer->CMD &= ~(TIMER_START_STOP_CLEAR_MASK);
        
        switch (timer_cfg->state)
        {
            case TIMER_OFF:
                timer->CMD |= TIMER_STOP_MASK;
                break;
            case TIMER_ON:
                timer->CMD |= TIMER_START_MASK;
                break;
            default:
                /* Empty */
                break;
        }
    }
    else
    {
        ret = INVALID_TIMER_STATE_INPUT;
    }

    return ret;
}

timer_error_type Timer_SetTopValue (timer_type * const timer, timer_config_type * const timer_cfg)
{
    if(timer_cfg->timerTopValue <= TIMER_MAX_LIMIT)
    {
        /*Cleared bits of timer top register*/
        timer->TOP &= ~(TIMER_MAX_LIMIT);
        timer->TOP |= timer_cfg->timerTopValue;

        return TIMER_NO_ERROR;
    }
    else
    {
        return TIMER_INVALID_TOP_VALUE_ERROR;
    }
}

timer_error_type Timer_InterruptEnable(timer_type * const timer)
{
    timer->IEN |= TIMER_OVERFLOW_INTERRUPT_ENABLE_MASK; 
    
    return TIMER_NO_ERROR;
}

timer_error_type Timer_Init (timer_type * const timer, timer_config_type * const timer_cfg)
{
    SetPrescalerOfClock(timer,timer_cfg);
    SetTimerClock(timer);

    Timer_SetMode(timer, timer_cfg);
    Timer_SetTopValue (timer, timer_cfg);
    Timer_InterruptEnable(timer);

    return TIMER_NO_ERROR;
}

timer_error_type Timer_ClearInterruptFlag(timer_type * const timer, timer_config_type * const timer_cfg)
{
    if(timer_cfg->mode < INVALID_COUNTER_MODE)
    {
        switch(timer_cfg->mode)
        {
            case UP_COUNT_MODE:
                timer->IFC |= TIMER_OVERFLOW_INTERRUPT_CLEAR_FLAG;
                break;
            case DOWN_COUNT_MODE:
                timer->IFC |= TIMER_UNDERFLOW_INTERRUPT_CLEAR_FLAG;
                break;
            case UP_DOWN_COUNT_MODE:
            case QUADRATURE_DECODER_MODE:
            default:
                /* Empty */
                break;

        }
        return TIMER_NO_ERROR;
    }
    return INVALID_TIMER_COUNTER_MODE_ERROR;
}