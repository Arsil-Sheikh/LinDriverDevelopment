/******************************************************************************
* FILENAME : main.c
* DESCRIPTION : describe here what the file contains
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

/********** Header Inclusion *************************************************/
#include "gpio.h"
#include "clocks.h"
#include "timer.h"
#include "nvic.h"
#include "uart.h"
#include "isr.h"
#include "lin.h"


timer_config_type timer;

usart_config_type usart;

Lin_PduType lin;

uint8_t data_bytes[8] = {0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8};

uint8_t buffer = 0;

int main(void)
{
    gpio_pin_type gpio_config [2] = {
        {
            GPIO_PE,
            PIN_11,
            GPIO_DIR_IN,
            STANDARD_MODE,
            INPUT
        },
        {
            GPIO_PE,
            PIN_10,
            GPIO_DIR_OUT,
            STANDARD_MODE,
            PUSH_PULL
        }
    };

    Clock_Init();
    // Initiallize_InterruptController();
    
    for (uint8_t a = 0U; a < 2; a++)
    {
        Gpio_write(&gpio_config[a], GPIO_HIGH);
        Gpio_InitPin(&gpio_config[a]);
        
    }

    // Enable_Interrupts();

    usart.baudRate = BAUDRATE_9600;
    usart.dataBits = USART_SET_8_DATA_BITS;
    usart.mode = ASYNCHORONOUS_MODE;
    usart.overSamplingMode = USART_OVER_SAMPLING_16X_MODE;
    usart.parityMode = NONE_PARITY;
    usart.stopBits = ONE_STOP_BIT;

    Usart_Init(USART_0, &usart);

    Usart_EnableInterrupt(USART_0);

    lin.Cs = LIN_ENHANCED_MODE;
    lin.Pid = 0xBAUL;
    lin.SduPtr = data_bytes;
    lin.Dl = 0x8UL;
    lin.Drc = LIN_MASTER_TO_SLAVE;

    Lin_SendFrame(&lin , USART_0, &usart);

    Lin_SendResponse(&lin, USART_0);
    

    while(1)
    {
    }
}

void Timer_1_Isr(void)
{
    Timer_ClearInterruptFlag (TIMER_1, &timer);
    Gpio_toggle(GPIO_PF, PIN_4);
}

void Usart_0_Tx_Isr(void)
{
    Usart_0_ClearInterruptFlag(USART_0);
}

void Usart_0_Rx_Isr(void)
{
    buffer = Usart_ReceiveData(USART_0);
    Usart_SendData(USART_0, buffer);
}
