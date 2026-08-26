/******************************************************************************
* FILENAME : lin.h 
* DESCRIPTION : This file contains all the data types prototypes and
* enumerations which are needed in lin.c
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

#ifndef _LIN_H_
#define _LIN_H_

#include "uart.h"
/******************************************************************************
 *                            ENUMERATIONS
 * ****************************************************************************/

typedef enum 
{
    LIN_CLASSIC_MODE = 0,
    LIN_ENHANCED_MODE,
    LIN_INVALID_MODE

} Lin_FrameCsModelType;

typedef enum
{
    LIN_MASTER_TO_SLAVE = 0,
    LIN_SLAVE_TO_MASTER,
    LIN_SLAVE_TO_SLAVE,
    LIN_INVALID_DIRECTION

} Lin_FrameResponseType;

typedef enum
{
    LIN_NO_ERROR = 0,
    INVALID_LIN_MODE_ERROR,
    LIN_BUSY_ERROR,
    INVALID_LIN_DIRECTION_ERROR

} Lin_ErrorType;

/*****************************************************************************
 *                              DATA-TYPES
 * ***************************************************************************/

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned long      uint32_t;
typedef unsigned long long uint64_t;
typedef float              float32_t;
typedef double             float64_t;

typedef uint8_t            Lin_FramePidType;
typedef uint8_t            Lin_FrameDlType;



typedef struct Lin_header_tag
{
    Lin_FramePidType Pid;
    Lin_FrameCsModelType Cs;
    Lin_FrameResponseType Drc;
    Lin_FrameDlType  Dl;
    uint8_t * SduPtr; 

} Lin_PduType;


/******************************************************************************
 *                            MACROS
 * ****************************************************************************/

#define LIN_SYNC                                                            (0x55UL)

#define LIN_BREAK_BAUDRATE_600_CLDDIV_MANTISSA                              (0xA8UL)
#define LIN_BREAK_BAUDRATE_1200_CLDDIV_MANTISSA                             (0x53UL)
#define LIN_BREAK_BAUDRATE_2400_CLDDIV_MANTISSA                             (0x29UL)
#define LIN_BREAK_BAUDRATE_4800_CLDDIV_MANTISSA                             (0x14UL)
#define LIN_BREAK_BAUDRATE_9600_CLDDIV_MANTISSA                             (0x16UL)
#define LIN_BREAK_BAUDRATE_14400_CLDDIV_MANTISSA                            (0x6UL)
#define LIN_BREAK_BAUDRATE_19200_CLDDIV_MANTISSA                            (0x4UL)
#define LIN_BREAK_BAUDRATE_28800_CLDDIV_MANTISSA                            (0x2UL)
#define LIN_BREAK_BAUDRATE_38400_CLDDIV_MANTISSA                            (0x1UL)
#define LIN_BREAK_BAUDRATE_57600_CLDDIV_MANTISSA                            (0x0UL)
#define LIN_BREAK_BAUDRATE_76800_CLDDIV_MANTISSA                            (0x0UL)
#define LIN_BREAK_BAUDRATE_115200_CLDDIV_MANTISSA                           (0x0UL)
#define LIN_BREAK_BAUDRATE_230400_CLDDIV_MANTISSA                           (0x0UL)

#define LIN_BREAK_BAUDRATE_600_CLDDIV_FRACTIONAL                            (0x1UL)
#define LIN_BREAK_BAUDRATE_1200_CLDDIV_FRACTIONAL                           (0x2UL)
#define LIN_BREAK_BAUDRATE_2400_CLDDIV_FRACTIONAL                           (0x1UL)
#define LIN_BREAK_BAUDRATE_4800_CLDDIV_FRACTIONAL                           (0x1UL)
#define LIN_BREAK_BAUDRATE_9600_CLDDIV_FRACTIONAL                           (0x0UL)
#define LIN_BREAK_BAUDRATE_14400_CLDDIV_FRACTIONAL                          (0x0UL)
#define LIN_BREAK_BAUDRATE_19200_CLDDIV_FRACTIONAL                          (0x1UL)
#define LIN_BREAK_BAUDRATE_28800_CLDDIV_FRACTIONAL                          (0x2UL)
#define LIN_BREAK_BAUDRATE_38400_CLDDIV_FRACTIONAL                          (0x2UL)
#define LIN_BREAK_BAUDRATE_57600_CLDDIV_FRACTIONAL                          (0x3UL)
#define LIN_BREAK_BAUDRATE_76800_CLDDIV_FRACTIONAL                          (0x1UL)
#define LIN_BREAK_BAUDRATE_115200_CLDDIV_FRACTIONAL                         (0x0UL)
#define LIN_BREAK_BAUDRATE_230400_CLDDIV_FRACTIONAL                         (0x0UL)

#define LIN_MANTISSA_OFFSET                                                 (0x8UL)
#define LIN_FRACTIONAL_OFFSET                                               (0x6UL)

#define CLEAR_THE_CLK_DIV_REGISTER                                          (0x0UL)

#define MAX_LIMIT                                                           (255UL)
#define MAX_LIMIT_CONDITION                                                 (256UL)
#define SUM_INITIAL_VALUE                                                   (0UL)

#define DATA_LENGTH_INITIAL_VALUE                                           (0UL)
#define DATA_LENGTH_FINAL_VALUE                                             (8UL)

#define BREAK                                                               (0x00UL)
#define SYNC                                                                (0x55UL)

#define DELAY_START                                                         (0UL)
#define DELAY_END                                                           (1000UL)



/******************************************************************************
 *                            FUNCTION-PROTOTYPES
 * ****************************************************************************/
extern Lin_ErrorType Lin_SendFrame (Lin_PduType * const lin , usart_type * const usart , usart_config_type *const usart_cfg);
extern Lin_ErrorType Lin_SendResponse (Lin_PduType * const lin , usart_type * const usart);

#endif /* End of _LIN_H_ */
