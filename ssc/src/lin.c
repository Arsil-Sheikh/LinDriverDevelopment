/******************************************************************************
* FILENAME : lin.c
* DESCRIPTION : This file contains all the library functions which are required
* by the lin in order to function in asynchoronous mode.
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

/********** Header Inclusion *************************************************/
#include "lin.h"
#include "uart.h"

/**
 * @brief Lin_BreakBaudRate 
 * 
 * @param lin 
 * @param usart 
 * @param usart_cfg 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_BreakBaudRate (Lin_PduType * const lin , usart_type * const usart , usart_config_type *const usart_cfg)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    usart->CLKDIV = CLEAR_THE_CLK_DIV_REGISTER;

    switch (usart_cfg->baudRate)
        {
        case BAUDRATE_600:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_600_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_600_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_1200:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_1200_CLDDIV_MANTISSA<< LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_1200_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_2400:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_2400_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_2400_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_4800:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_4800_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_4800_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_9600:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_9600_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_9600_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_14400:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_14400_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_14400_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_19200:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_19200_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_19200_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_28800:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_28800_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_28800_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_38400:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_38400_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_38400_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_57600:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_57600_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_57600_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_76800:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_76800_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_76800_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_115200:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_115200_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_115200_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        case BAUDRATE_230400:
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_230400_CLDDIV_MANTISSA << LIN_MANTISSA_OFFSET);
            usart->CLKDIV |= (LIN_BREAK_BAUDRATE_230400_CLDDIV_FRACTIONAL << LIN_FRACTIONAL_OFFSET);
            break;
        default:
            /* Empty */
            break;
    }
    
    return ret;
}

/**
 * @brief Lin_SendData sends the data on lin bus.
 * 
 * @param usart 
 * @param character 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_SendData (usart_type* usart , uint8_t character)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    while((usart->STATUS & TXBL_STATUS_MASK) != TXBL_STATUS_MASK);
    
    usart->TXDATA = (uint32_t) character;

    return ret;
}

/**
 * @brief Lin_SendBreak sends the break in the frame of lin.
 * 
 * @param lin 
 * @param usart 
 * @param usart_cfg 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_SendBreak (Lin_PduType * const lin , usart_type * const usart , usart_config_type *const usart_cfg)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    Lin_BreakBaudRate (lin , usart , usart_cfg);

    for(int delay = DELAY_START; delay < DELAY_END;)
    {
        delay++;
    }

    Lin_SendData(usart , BREAK);

    // Usart_SetClkDiv(usart, usart_cfg);

    

    return ret;
}

/**
 * @brief Lin_SendSync sends the sync field in the lin frame.
 * 
 * @param lin 
 * @param usart 
 * @param usart_cfg 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_SendSync (Lin_PduType * const lin , usart_type * const usart, usart_config_type *const usart_cfg)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

     for(int delay = DELAY_START; delay < DELAY_END;)
    {
        delay++;
    }

    Usart_SetClkDiv(usart, usart_cfg);

    Lin_SendData(usart , SYNC);

    return ret;
}

/**
 * @brief Lin_SendDataBits sends the databits in the lin frame.
 * 
 * @param lin 
 * @param usart 
 * @param usart_cfg 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_SendDataBytes (Lin_PduType * const lin , usart_type * const usart)
{
    Lin_ErrorType ret = LIN_NO_ERROR;
    
    for(uint8_t data_iterator = 0U; data_iterator < 8U; data_iterator++)
    {
        Lin_SendData(usart , *((lin->SduPtr) + data_iterator));
    }

    return ret;   
}

/**
 * @brief Lin_SendId sends the id field in the lin frame.
 * 
 * @param lin 
 * @param usart 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_SendPid (Lin_PduType * const lin , usart_type * const usart)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    Lin_SendData(usart , lin->Pid);

    return ret;
}

static Lin_ErrorType Lin_ClassicCheckSum (Lin_PduType * const lin , usart_type * const usart)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    uint16_t checkSum = SUM_INITIAL_VALUE;

     for(uint8_t data_length = DATA_LENGTH_INITIAL_VALUE; data_length < DATA_LENGTH_FINAL_VALUE; data_length++)
    {
        checkSum = checkSum + *(lin->SduPtr + data_length);

        if(checkSum >= MAX_LIMIT_CONDITION)
        {
            checkSum = MAX_LIMIT - checkSum;
        }
    }

    checkSum = ~(checkSum);
    checkSum = (uint8_t)(checkSum); 

    Lin_SendData (usart , checkSum);

    return ret;
}

/**
 * @brief  Lin_EnhancedCheckSum calculates the checksum of enhanced lin 
 * 
 * @param lin 
 * @param usart 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_EnhancedCheckSum (Lin_PduType * const lin , usart_type * const usart)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    uint16_t checkSum = SUM_INITIAL_VALUE;

     for(uint8_t data_length = DATA_LENGTH_INITIAL_VALUE; data_length < DATA_LENGTH_FINAL_VALUE; data_length++)
    {
        checkSum = checkSum + *(lin->SduPtr + data_length);

        if(checkSum >= MAX_LIMIT_CONDITION)
        {
            checkSum = MAX_LIMIT - checkSum;
        }
    }

    checkSum = checkSum + lin->Pid;

    if(checkSum >= MAX_LIMIT_CONDITION)
        {
            checkSum = MAX_LIMIT - checkSum;
        }

    checkSum = ~(checkSum);
    checkSum = (uint8_t)(checkSum); 

    Lin_SendData (usart , checkSum);

    return ret;
}
/**
 * @brief Lin_SendCheckSum is used to sends the checksum of lin frame.
 * 
 * @param lin 
 * @param usart 
 * @return Lin_ErrorType 
 */
static Lin_ErrorType Lin_SendCheckSum (Lin_PduType * const lin , usart_type * const usart)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    if ((lin->Cs < LIN_INVALID_MODE) && (lin->Cs >= LIN_CLASSIC_MODE))
    {
        switch (lin->Cs)
        {
            case LIN_CLASSIC_MODE:
                Lin_ClassicCheckSum(lin , usart);
                break;
            case LIN_ENHANCED_MODE:
                Lin_EnhancedCheckSum(lin, usart);
                break;
            default:
                /* Empty */
                break;
        }
    }
    else
    {
        ret = INVALID_LIN_MODE_ERROR;
    }

    return ret;
}

/**
 * @brief Lin_SendHeader sends the header in the lin frame.
 * 
 * @param lin 
 * @param usart 
 * @param usart_cfg 
 * @return Lin_ErrorType 
 */
Lin_ErrorType Lin_SendFrame (Lin_PduType * const lin , usart_type * const usart , usart_config_type *const usart_cfg)
{
    Lin_ErrorType ret = LIN_NO_ERROR;
    
    Lin_SendBreak (lin , usart , usart_cfg);
    Lin_SendSync (lin , usart, usart_cfg);
    Lin_SendPid (lin , usart);

    return ret;
}

/**
 * @brief Lin_SendResponse sends the response in the lin frame. 
 * 
 * @param lin 
 * @param usart 
 * @param usart_cfg 
 * @return Lin_ErrorType 
 */
Lin_ErrorType Lin_SendResponse (Lin_PduType * const lin , usart_type * const usart)
{
    Lin_ErrorType ret = LIN_NO_ERROR;

    Lin_SendDataBytes (lin , usart);
    Lin_SendCheckSum(lin , usart);

    return ret;
}