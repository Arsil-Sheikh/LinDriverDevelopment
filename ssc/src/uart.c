/******************************************************************************
* FILENAME : uart.c
* DESCRIPTION : This file contains all the library functions which are required
* by the USART in order to function in asynchoronous mode.
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

/********** Header Inclusion *************************************************/
#include "uart.h"

/********** API's Implementation *********************************************/

/**
 * @brief Usart_SetMode sets the asynchoronous or synchoronous mode of usart
 * 
 * @param usart 
 * @param usart_cfg 
 * @return usart_error_type 
 */
static usart_error_type Usart_SetMode (usart_type* const usart , usart_config_type * const usart_cfg)
{
    usart_error_type ret = USART_NO_ERROR;

    if(usart_cfg->mode < INVALID_USART_MODE)
    {
        usart->CTRL &= ~(USART_MODE_CLEAR_MASK);

        switch (usart_cfg->mode)
        {
            case ASYNCHORONOUS_MODE:
                usart->CTRL |= USART_ASYNCHORONOUS_MODE_MASK;
                break;
            case SYNCHORONOUS_MODE:
                usart->CTRL |= USART_SYNCHORONOUS_MODE_MASK;
                break;
            default:
                /* Empty */
                break;
        }
        return ret;
        
    }
    else
    {
        ret = INVALID_USART_MODE_ERROR;

        return ret;
    }
}

/**
 * @brief Usart_SetOverSampling sets the oversampling rate
 * 
 * @param usart 
 * @param usart_cfg 
 * @return usart_error_type 
 */
static usart_error_type Usart_SetOverSampling (usart_type* const usart , usart_config_type * const usart_cfg)
{
    usart_error_type ret = USART_NO_ERROR;

    if(usart_cfg->overSamplingMode < INVALID_OVERSAMPLING_MODE)
    {
        usart->CTRL &= ~(USART_OVER_SAMPLING_MODE_CLEAR_MASK);

        switch(usart_cfg->overSamplingMode)
        {
            case OVERSAMPLING_16X:
                usart->CTRL |= USART_OVER_SAMPLING_16X_MODE;
                break;
            case OVERSAMPLING_8X:
                usart->CTRL |= USART_OVER_SAMPLING_8X_MODE;
                break;
            case OVERSAMPLING_6X:
                usart->CTRL |= USART_OVER_SAMPLING_6X_MODE;
                break;
            case OVERSAMPLING_4X:
                usart->CTRL |= USART_OVER_SAMPLING_4X_MODE;
                break;
            default:
                /* Empty */
                break;
        }
        return ret;
    }
    else
    {
        ret = INVALID_OVER_SAMPLING_ERROR;

        return ret;
    }
}

/**
 * @brief Usart_SetDataBits sets the number of data bits to sent or read
 * 
 * @param usart 
 * @param usart_cfg 
 * @return usart_error_type 
 */
static usart_error_type Usart_SetDataBits (usart_type* const usart , usart_config_type * const usart_cfg)
{
    usart_error_type ret = USART_NO_ERROR;

    if(usart_cfg->dataBits < INVALID_DATA_BITS)
    {
        switch (usart_cfg->dataBits)
        {
            case USART_SET_4_DATA_BITS:
                usart->FRAME |= USART_SET_4_DATA_BITS_MASK;
                break;
            case USART_SET_5_DATA_BITS:
                usart->FRAME |= USART_SET_5_DATA_BITS_MASK;
                break;
            case USART_SET_6_DATA_BITS:
                usart->FRAME |= USART_SET_6_DATA_BITS_MASK;
                break;
            case USART_SET_7_DATA_BITS:
                usart->FRAME |= USART_SET_7_DATA_BITS_MASK;
                break;
            case USART_SET_8_DATA_BITS:
                usart->FRAME |= USART_SET_8_DATA_BITS_MASK;
                break;
            case USART_SET_9_DATA_BITS:
                usart->FRAME |= USART_SET_9_DATA_BITS_MASK;
                break;
            case USART_SET_10_DATA_BITS:
                usart->FRAME |= USART_SET_10_DATA_BITS_MASK;
                break;
            case USART_SET_11_DATA_BITS:
                usart->FRAME |= USART_SET_11_DATA_BITS_MASK;
                break;
            case USART_SET_12_DATA_BITS:
                usart->FRAME |= USART_SET_12_DATA_BITS_MASK;
                break;
            case USART_SET_13_DATA_BITS:
                usart->FRAME |= USART_SET_13_DATA_BITS_MASK;
                break;
            case USART_SET_14_DATA_BITS:
                usart->FRAME |= USART_SET_14_DATA_BITS_MASK;
                break;
            case USART_SET_15_DATA_BITS:
                usart->FRAME |= USART_SET_15_DATA_BITS_MASK;
                break;
            case USART_SET_16_DATA_BITS:
                usart->FRAME |= USART_SET_16_DATA_BITS_MASK;
                break;
            case INVALID_DATA_BITS:
            default:
                /* Empty */
                break;
        }

        return ret;
    }
    else
    {
        ret = INVALID_DATA_BITS_ERROR;

        return ret;
    }

}

/**
 * @brief Usart_SetParityMode enables the parity check for the data integrity 
 * 
 * @param usart 
 * @param usart_cfg 
 * @return usart_error_type 
 */
static usart_error_type Usart_SetParityMode (usart_type* const usart , usart_config_type * const usart_cfg)
{
    usart_error_type ret = USART_NO_ERROR;

    if(usart_cfg->parityMode < INVALID_PARITY)
    {
        switch (usart_cfg->parityMode)
        {
            case NONE_PARITY:
                usart->FRAME |= NONE_PARITY_MODE_MASK;
                break;
            case EVEN_PARITY:
                usart->FRAME |= EVEN_PARITY_MODE_MASK;
                break;
            case ODD_PARITY:
                usart->FRAME |= ODD_PARITY_MODE_MASK;
                break;
            default:
                /* Empty */
                break;
        }

        return ret;
    }
    else
    {
        ret = INVALID_PARITY_BIT_MODE_ERROR;

        return ret;
    }
}

/**
 * @brief Usart_SetStopBits tells the peripheral at what point the databits end
 * whether there would be half stop bit or one stop bit or two
 * 
 * @param usart 
 * @param usart_cfg 
 * @return usart_error_type 
 */
static usart_error_type Usart_SetStopBits (usart_type* const usart , usart_config_type * const usart_cfg)
{
    usart_error_type ret = USART_NO_ERROR;

    if(usart_cfg->stopBits < INVALID_STOP_BITS)
    {
        switch (usart_cfg->stopBits)
        {
            case HALF_STOP_BIT:
                usart->FRAME |= HALF_STOP_BIT_MASK;
                break;
            case ONE_STOP_BIT:
                usart->FRAME |= ONE_STOP_BIT_MASK;
                break;
            case ONE_AND_HALF_STOP_BIT:
                usart->FRAME |= ONE_AND_HALF_STOP_BIT_MASK;
                break;
            case TWO_STOP_BITS:
                usart->FRAME |= TWO_STOP_BITS_MASK;
                break;
            case INVALID_STOP_BITS:
            default:
                /* Empty */
                break;
        }

        return ret;
    }
    else
    {
        ret = INVALID_STOP_BITS_ERROR;
        
        return ret;
    }
}

/**
 * @brief Usart_SetClkDiv calculates the clk div value which is 
 * required in order to obtain the required baudrate
 * 
 * @param usart 
 * @param usart_cfg 
 * @return usart_error_type 
 */
usart_error_type Usart_SetClkDiv (usart_type* const usart , usart_config_type * const usart_cfg)
{
    usart_error_type ret =  USART_NO_ERROR;
    
    usart->CLKDIV = 0;

    if(usart_cfg->baudRate < INVALID_BAUDRATE)
    {
        switch (usart_cfg->baudRate)
        {
        case BAUDRATE_600:
            usart->CLKDIV |= (BAUD_RATE_600_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_600_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_1200:
            usart->CLKDIV |= (BAUD_RATE_1200_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_1200_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_2400:
            usart->CLKDIV |= (BAUD_RATE_2400_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_2400_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_4800:
            usart->CLKDIV |= (BAUD_RATE_4800_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_4800_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_9600:
            usart->CLKDIV |= (BAUD_RATE_9600_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_9600_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_14400:
            usart->CLKDIV |= (BAUD_RATE_14400_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_14400_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_19200:
            usart->CLKDIV |= (BAUD_RATE_19200_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_19200_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_28800:
            usart->CLKDIV |= (BAUD_RATE_28800_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_28800_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_38400:
            usart->CLKDIV |= (BAUD_RATE_38400_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_38400_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_57600:
            usart->CLKDIV |= (BAUD_RATE_57600_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_57600_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_76800:
            usart->CLKDIV |= (BAUD_RATE_76800_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_76800_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_115200:
            usart->CLKDIV |= (BAUD_RATE_115200_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_115200_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        case BAUDRATE_230400:
            usart->CLKDIV |= (BAUD_RATE_230400_MANTISSA << MANTISSA_OFFSET);
            usart->CLKDIV |= (BAUD_RATE_230400_FRACTIONAL_PART << FRACTIONAL_PART_OFFSET);
            break;
        
        default:
            break;
        }
        return ret;
    }
    else
    {
        ret = INVALID_BAUDRATE_ERROR;

        return ret;
    }

}

/**
 * @brief Usart_enableTx enables the usart TX (Transmission)
 * 
 * @param usart 
 * @return usart_error_type 
 */
static usart_error_type Usart_enableTx (usart_type* const usart)
{
    usart_error_type ret = USART_NO_ERROR;
    
    usart->CMD |= TX_ENABLE_MASK;

    usart->ROUTE |= TX_PEN;

    return ret;
}

/**
 * @brief Usart_enableRx enables the usart RX (Reception) 
 * 
 * @param usart 
 * @return usart_error_type 
 */
static usart_error_type Usart_enableRx (usart_type* const usart)
{
    usart_error_type ret = USART_NO_ERROR;
    
    usart->CMD |= RX_ENABLE_MASK;

    usart->ROUTE |= RX_PEN;

    return ret;
}

/**
 * @brief Usart_Init initializes the usart
 * 
 * @param usart 
 * @param usart_cfg 
 * @return usart_error_type 
 */
usart_error_type Usart_Init (usart_type* usart , usart_config_type * const usart_cfg)
{
    usart_error_type ret = USART_NO_ERROR;

    Usart_SetMode (usart , usart_cfg);
    Usart_SetOverSampling (usart , usart_cfg);
    Usart_SetDataBits (usart , usart_cfg);
    Usart_SetParityMode (usart , usart_cfg);
    Usart_SetStopBits (usart , usart_cfg);
    Usart_SetClkDiv (usart , usart_cfg);
    Usart_enableTx (usart);
    // Usart_enableRx (usart);

    // usart->CMD = 0b111001010101;

    return ret;

}

/**
 * @brief Usart_SendData is used to send the data
 * 
 * @param usart 
 * @return usart_error_type 
 */
usart_error_type Usart_SendData (usart_type* usart , uint8_t character)
{
    usart_error_type ret = USART_NO_ERROR;

    if((usart->STATUS & TXBL_STATUS_MASK) == TXBL_STATUS_MASK)
    {
        usart->TXDATA = (uint32_t) character;
    }
    else
    {
        ret = USART_BUSY_ERROR;
    }

    return ret;
}

/**
 * @brief Usart_ReceiveData receives the data from 
 * serial.
 * 
 * @param usart 
 * @return uint8_t 
 */
uint8_t Usart_ReceiveData (usart_type* usart)
{
    uint8_t character = 0U;

    character = usart->RXDATA;

    return character;
}

/**
 * @brief Usart_PrintData prints data on the serial terminal
 * 
 * @param usart 
 * @param string 
 * @return usart_error_type 
 */
usart_error_type Usart_PrintData (usart_type* usart , uint8_t *string)
{
    usart_error_type ret = USART_NO_ERROR;

    while (*string != '\0')
    {
        if((usart->STATUS & TXBL_STATUS_MASK) == TXBL_STATUS_MASK)
        {
            usart->TXDATA = (uint32_t) *string;

            string++;
        } 
        else
        {
            ret = USART_BUSY_ERROR;
        }
    }

    return ret;
}

/**
 * @brief Usart_EnableInterrupt enable the interrupt of usart Tx
 *  and usart Rx
 * @param usart 
 * @return usart_error_type 
 */
usart_error_type Usart_EnableInterrupt(usart_type* usart)
{
    usart_error_type ret = USART_NO_ERROR;

    /* Enables the transmission interrupt */
    usart->IEN |= ENABLE_TXC_INTERRUPT;

    /* Enables the transmission interrupt */
    usart->IEN |= ENABLE_RX_DATA_VALID;

    return ret;
}

/**
 * @brief Usart_0_ClearInterruptFlag clears the TXC flag in 
 * usart IF register.
 * 
 * @param usart 
 * @return usart_error_type 
 */
usart_error_type Usart_0_ClearInterruptFlag(usart_type* usart)
{
    usart_error_type ret = USART_NO_ERROR;

    usart->IFC |= CLEAR_TXC_INTERRUPT;

    return ret;
}

/**
 * @brief Usart_0_RX_ClearInterruptFlag clears the interrupt flag.
 * 
 * @param usart 
 * @return usart_error_type 
 */
usart_error_type Usart_0_RX_ClearInterruptFlag(usart_type* usart)
{
    usart_error_type ret = USART_NO_ERROR;

    usart->IFC |= CLEAR_RX_FULL_INTERRUPT;

    return ret;   
}
