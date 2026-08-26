/******************************************************************************
* FILENAME : uart.h 
* DESCRIPTION : This file contains the data types and macros which are used in 
* uart.c and the prototypes of all functions which are defined in uart.c 
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

#ifndef _UART_H_
#define _UART_H_

/*****************************************************************************
 *                              DATA-TYPES
 * ***************************************************************************/

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned long      uint32_t;
typedef unsigned long long uint64_t;
typedef float              float32_t;
typedef double             float64_t;

/******************************************************************************
 *                            ENUMERATIONS
 * ****************************************************************************/

typedef enum
{
    ASYNCHORONOUS_MODE = 0,
    SYNCHORONOUS_MODE,
    INVALID_USART_MODE

} usart_mode_type;

typedef enum
{
    OVERSAMPLING_16X = 0,
    OVERSAMPLING_8X,
    OVERSAMPLING_6X,
    OVERSAMPLING_4X,
    INVALID_OVERSAMPLING_MODE,

} usart_over_sampling_mode_type;

typedef enum
{
    USART_SET_4_DATA_BITS = 0,
    USART_SET_5_DATA_BITS,
    USART_SET_6_DATA_BITS,
    USART_SET_7_DATA_BITS,
    USART_SET_8_DATA_BITS,
    USART_SET_9_DATA_BITS,
    USART_SET_10_DATA_BITS,
    USART_SET_11_DATA_BITS,
    USART_SET_12_DATA_BITS,
    USART_SET_13_DATA_BITS,
    USART_SET_14_DATA_BITS,
    USART_SET_15_DATA_BITS,
    USART_SET_16_DATA_BITS,
    INVALID_DATA_BITS

} usart_data_bits_type;

typedef enum
{
    NONE_PARITY = 0,
    EVEN_PARITY,
    ODD_PARITY,
    INVALID_PARITY

} usart_parity_bit_mode_type;

typedef enum
{
    HALF_STOP_BIT = 0,          
    ONE_STOP_BIT,            
    ONE_AND_HALF_STOP_BIT,   
    TWO_STOP_BITS,
    INVALID_STOP_BITS

} usart_stop_bits_type;

typedef enum
{
    USART_NO_ERROR = 0,
    USART_BUSY_ERROR,
    INVALID_USART_MODE_ERROR,
    INVALID_OVER_SAMPLING_ERROR,
    INVALID_DATA_BITS_ERROR,
    INVALID_PARITY_BIT_MODE_ERROR,
    INVALID_STOP_BITS_ERROR,
    INVALID_BAUDRATE_ERROR

} usart_error_type;

typedef enum
{
    BAUDRATE_600 = 0,
    BAUDRATE_1200,
    BAUDRATE_2400,
    BAUDRATE_4800,
    BAUDRATE_9600,
    BAUDRATE_14400,
    BAUDRATE_19200,
    BAUDRATE_28800,
    BAUDRATE_38400,
    BAUDRATE_57600,
    BAUDRATE_76800,
    BAUDRATE_115200,
    BAUDRATE_230400,
    INVALID_BAUDRATE

} usart_baudrate_type;

typedef struct usart_tag
{
    volatile uint32_t CTRL;
    volatile uint32_t FRAME;
    volatile uint32_t TRIGCTRL;
    volatile uint32_t CMD;
    volatile uint32_t STATUS;
    volatile uint32_t CLKDIV;
    volatile uint32_t RXDATAX;
    volatile uint32_t RXDATA;
    volatile uint32_t RXDOUBLEX;
    volatile uint32_t RXDOUBLE;
    volatile uint32_t RXDATAXP;
    volatile uint32_t RXDOUBLEXP;
    volatile uint32_t TXDATAX;
    volatile uint32_t TXDATA;
    volatile uint32_t TXDOUBLEX;
    volatile uint32_t TXDOUBLE;
    volatile uint32_t IF;
    volatile uint32_t IFS;
    volatile uint32_t IFC;
    volatile uint32_t IEN;
    volatile uint32_t IRCTRL;
    volatile uint32_t ROUTE;
    volatile uint32_t INPUT;
    volatile uint32_t I2SCTRL;

} usart_type;

typedef struct usart_config_tag
{
    usart_mode_type mode;
    usart_over_sampling_mode_type overSamplingMode;
    usart_data_bits_type dataBits;
    usart_parity_bit_mode_type parityMode;
    usart_stop_bits_type stopBits;
    usart_baudrate_type baudRate;

} usart_config_type;


/******************************************************************************
 *                            MACROS
 * ****************************************************************************/


#define USART_0                                                                 ((usart_type*)(0x4000C000UL))
#define USART_1                                                                 ((usart_type*)(0x4000C400UL))
    
#define USART_ASYNCHORONOUS_MODE_MASK                                           (0x0UL << 0UL)
#define USART_SYNCHORONOUS_MODE_MASK                                            (0x1UL << 0UL)
    
#define USART_MODE_CLEAR_MASK                                                   (0x1UL << 0UL)
#define USART_OVER_SAMPLING_MODE_CLEAR_MASK                                     (0x3UL << 5UL)
    
#define USART_OVER_SAMPLING_16X_MODE                                            (0x0UL << 5UL)
#define USART_OVER_SAMPLING_8X_MODE                                             (0x1UL << 5UL)
#define USART_OVER_SAMPLING_6X_MODE                                             (0x2UL << 5UL)
#define USART_OVER_SAMPLING_4X_MODE                                             (0x3UL << 5UL)

#define USART_SET_4_DATA_BITS_MASK                                              (0x1UL << 0UL)
#define USART_SET_5_DATA_BITS_MASK                                              (0x2UL << 0UL)
#define USART_SET_6_DATA_BITS_MASK                                              (0x3UL << 0UL)
#define USART_SET_7_DATA_BITS_MASK                                              (0x4UL << 0UL)
#define USART_SET_8_DATA_BITS_MASK                                              (0x5UL << 0UL)
#define USART_SET_9_DATA_BITS_MASK                                              (0x6UL << 0UL)
#define USART_SET_10_DATA_BITS_MASK                                             (0x7UL << 0UL)
#define USART_SET_11_DATA_BITS_MASK                                             (0x8UL << 0UL)
#define USART_SET_12_DATA_BITS_MASK                                             (0x9UL << 0UL)
#define USART_SET_13_DATA_BITS_MASK                                             (0xAUL << 0UL)
#define USART_SET_14_DATA_BITS_MASK                                             (0xBUL << 0UL)
#define USART_SET_15_DATA_BITS_MASK                                             (0xCUL << 0UL)
#define USART_SET_16_DATA_BITS_MASK                                             (0xDUL << 0UL)

#define NONE_PARITY_MODE_MASK                                                   (0x0UL << 8UL)    
#define EVEN_PARITY_MODE_MASK                                                   (0x2UL << 8UL)
#define ODD_PARITY_MODE_MASK                                                    (0x3UL << 8UL)

#define HALF_STOP_BIT_MASK                                                      (0x0UL << 12UL)
#define ONE_STOP_BIT_MASK                                                       (0x1UL << 12UL)
#define ONE_AND_HALF_STOP_BIT_MASK                                              (0x2UL << 12UL)
#define TWO_STOP_BITS_MASK                                                      (0x3UL << 12UL)

#define BAUD_RATE_600_MANTISSA                                                  (0x67UL)
#define BAUD_RATE_1200_MANTISSA                                                 (0x33UL)
#define BAUD_RATE_2400_MANTISSA                                                 (0x19UL)
#define BAUD_RATE_4800_MANTISSA                                                 (0xCUL)
#define BAUD_RATE_9600_MANTISSA                                                 (0x5UL)
#define BAUD_RATE_14400_MANTISSA                                                (0x3UL)
#define BAUD_RATE_19200_MANTISSA                                                (0x2UL)
#define BAUD_RATE_28800_MANTISSA                                                (0x1UL)
#define BAUD_RATE_38400_MANTISSA                                                (0x0UL)
#define BAUD_RATE_57600_MANTISSA                                                (0x0UL)
#define BAUD_RATE_76800_MANTISSA                                                (0x0UL)
#define BAUD_RATE_115200_MANTISSA                                               (0x0UL)
#define BAUD_RATE_230400_MANTISSA                                               (0x0UL)

#define BAUD_RATE_600_FRACTIONAL_PART                                           (0x0UL)
#define BAUD_RATE_1200_FRACTIONAL_PART                                          (0x0UL)
#define BAUD_RATE_2400_FRACTIONAL_PART                                          (0x0UL)
#define BAUD_RATE_4800_FRACTIONAL_PART                                          (0x0UL)
#define BAUD_RATE_9600_FRACTIONAL_PART                                          (0x2UL)
#define BAUD_RATE_14400_FRACTIONAL_PART                                         (0x0UL)
#define BAUD_RATE_19200_FRACTIONAL_PART                                         (0x0UL)
#define BAUD_RATE_28800_FRACTIONAL_PART                                         (0x1UL)
#define BAUD_RATE_38400_FRACTIONAL_PART                                         (0x1UL)
#define BAUD_RATE_57600_FRACTIONAL_PART                                         (0x0UL)
#define BAUD_RATE_76800_FRACTIONAL_PART                                         (0x0UL)
#define BAUD_RATE_115200_FRACTIONAL_PART                                        (0x0UL)
#define BAUD_RATE_230400_FRACTIONAL_PART                                        (0x0UL)



#define BAUD_RATE_9600_FRACTIONAL_EXT_PART                                      (0UL)

#define OVER_SAMPLING_16                                                        (16UL)
#define OVER_SAMPLING_8                                                         (8UL)
#define OVER_SAMPLING_6                                                         (6UL)
#define OVER_SAMPLING_4                                                         (4UL)

#define MANTISSA_OFFSET                                                         (8UL)
#define FRACTIONAL_PART_OFFSET                                                  (6UL)

#define TX_ENABLE_MASK                                                          (1UL << 2UL)
#define RX_ENABLE_MASK                                                          (1UL << 0UL)

#define F_HYPERCLK_VALUE                                                        (1000000UL)

#define TXC_STATUS_MASK                                                         (0x20UL)
#define TXBL_STATUS_MASK                                                        (0x40UL)
#define RX_VALID_STATUS_MASK                                                    (0x80UL)
#define USART_STATUS_TXBL                                                       (0X40UL)

#define TX_PEN                                                                  (0x2UL)
#define RX_PEN                                                                  (0x1UL)
#define TXBIL                                                                   (0x1000UL)

#define ENABLE_TXC_INTERRUPT                                                    (0x1UL)
#define ENABLE_RX_FULL_INTERRUPT                                                (0x8UL)
#define ENABLE_TXBL_INTERRUPT                                                   (0x2UL)
#define CLEAR_TXC_INTERRUPT                                                     (0x1UL)
#define CLEAR_RX_FULL_INTERRUPT                                                 (0x8UL)
#define ENABLE_RX_DATA_VALID                                                    (0x4UL)


/******************************************************************************
 *                            FUNCTION-PROTOTYPES
 * ****************************************************************************/

extern usart_error_type Usart_Init (usart_type* usart , usart_config_type * const usart_cfg);
extern usart_error_type Usart_SendData(usart_type* usart, uint8_t character);
extern usart_error_type Usart_EnableInterrupt(usart_type* usart);
extern usart_error_type Usart_0_ClearInterruptFlag(usart_type* usart);
extern usart_error_type Usart_PrintData (usart_type* usart , uint8_t *string);
extern uint8_t Usart_ReceiveData (usart_type* usart);
extern usart_error_type Usart_SetClkDiv (usart_type* const usart , usart_config_type * const usart_cfg);
extern void Usart_0_Tx_Isr(void);


#endif /* End of _UART_H_ */