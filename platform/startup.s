    .syntax unified
    
    .section .isr_vector
	.align 2

__isr_vector:
	.long	stackptr                      /* Top of Stack */
	.long	Reset_Handler                 /* Reset Handler */
	.long	NMI_Handler                   /* NMI_Handler */
	.long	HardFault_Handler             /* HardFault_Handler */
    .long   Reserved_0
    .long   Reserved_1
    .long   Reserved_2
    .long   Reserved_3
    .long   Reserved_4
    .long   Reserved_5
    .long   Reserved_6
    .long   SVCall
    .long   Reserved_7
    .long   Reserved_8
    .long   PendSV
    .long   Systic_Handler                /* Systic_Handler */
    .long   DMA_Handler                   /* DMA_Handler */
    .long   GPIO_EVEN_Handler             /* GPIO_EVEN_Handler */
    .long   TIMER_0_Handler               /* TIMER_0_Handler */
    .long   ACMP_0_Handler                /* ACMP_0_Handler */
    .long   ADC_0_Handler                 /* ADC_0_Handler */
    .long   I2C_0_Handler                 /* I2C_0_Handler */
    .long   GPIO_ODD_Handler              /* GPIO_ODD_Handler */
    .long   IRQ_Timer_1                   /* IRQ_Timer_1 */
    .long   USART_1_RX_Handler            /* USART_1_RX_Handler */
    .long   USART_1_TX_Handler            /* USART_1_TX_Handler */
    .long   LE_UART_0_Handler             /* LE_UART_Handler */
    .long   PCNT_0_Handler                /* PCNT_0_Handler */
    .long   RTC_Handler                   /* RTC_Handler */
    .long   CMU_Handler                   /* CMU_Handler */
    .long   VCMP_Handler                  /* VCMP_Handler */
    .long   MSC_Handler                   /* MSC_Handler */
    .long   AES_Handler                   /* AES_Handler */
    .long   IRQ_Usart_0_Rx            /* USART_0_RX_Handler */
    .long   IRQ_Usart_0_Tx            /* USART_0_TX_Handler */
    .long   USB_Handler                   /* USB_Handler */
    .long   TIMER_2_Handler               /* TIMER_2_Handler */
    
    .text
	.thumb
	.thumb_func

    /*This directive specifies that the following symbol is the name of a Thumb encoded
function. This information is necessary in order to allow the assembler
and linker to generate correct code for interworking between Arm and Thumb
instructions and should be used even if interworking is not going to be performed.*/
	
    .align	2
	.weak	Reset_Handler
    .type Reset_Handler, %function

Reset_Handler:
    ldr r0, = data_load_start
    ldr r2, =_startOfData
    ldr r3, =_endOfData 
dataCopy:
	cmp	r2, r3
	beq bssloadaddress
    ldr r1,[r0]
	str r1, [r2]
	adds r2, #4
    adds r0, #4
	b dataCopy
bssloadaddress:
    ldr r4, =_startOfBss
    ldr r5, =_endOfBss
    movs r6, #0
    ldr r7,[r6]
    b bssCopy
bssCopy:
	cmp	r4, r5
	beq main_call
	str r7, [r4]
	adds r4, #4
	b bssCopy
main_call:
    bl main

.type IRQ_Timer_1, %function
IRQ_Timer_1:
	b IRQ_Timer_1

    .type Default_Handler, %function
Default_Handler:
    b Default_Handler

HardFault_Handler:
	b HardFault_Handler

.weak NMI_Handler
.thumb_set NMI_Handler,Default_Handler

.weak HardFault_Handler
.thumb_set HardFault_Handler,Default_Handler

.weak Reserved_0
.thumb_set Reserved_0,Default_Handler

.weak Reserved_1
.thumb_set Reserved_1,Default_Handler

.weak Reserved_2
.thumb_set Reserved_2,Default_Handler

.weak Reserved_3
.thumb_set Reserved_3,Default_Handler

.weak Reserved_4
.thumb_set Reserved_4,Default_Handler

.weak Reserved_5
.thumb_set Reserved_5,Default_Handler

.weak Reserved_6
.thumb_set Reserved_6,Default_Handler

.weak SVCall
.thumb_set SVCall,Default_Handler

.weak Reserved_7
.thumb_set Reserved_7,Default_Handler

.weak Reserved_8
.thumb_set Reserved_8,Default_Handler

.weak PendSV
.thumb_set PendSV,Default_Handler

.weak Systic_Handler
.thumb_set Systic_Handler,Default_Handler

.weak DMA_Handler
.thumb_set DMA_Handler,Default_Handler

.weak GPIO_EVEN_Handler
.thumb_set GPIO_EVEN_Handler,Default_Handler

.weak TIMER_0_Handler
.thumb_set TIMER_0_Handler,Default_Handler

.weak ACMP_0_Handler
.thumb_set ACMP_0_Handler,Default_Handler

.weak ADC_0_Handler
.thumb_set ADC_0_Handler,Default_Handler

.weak I2C_0_Handler
.thumb_set I2C_0_Handler,Default_Handler

.weak GPIO_ODD_Handler
.thumb_set GPIO_ODD_Handler,Default_Handler

.weak IRQ_Timer_1
.thumb_set IRQ_Timer_1,Default_Handler

.weak USART_1_RX_Handler
.thumb_set USART_1_RX_Handler,Default_Handler

.weak USART_1_TX_Handler
.thumb_set USART_1_TX_Handler,Default_Handler

.weak LE_UART_0_Handler
.thumb_set LE_UART_0_Handler,Default_Handler

.weak PCNT_0_Handler
.thumb_set PCNT_0_Handler,Default_Handler

.weak RTC_Handler
.thumb_set RTC_Handler,Default_Handler

.weak CMU_Handler
.thumb_set CMU_Handler,Default_Handler

.weak VCMP_Handler
.thumb_set VCMP_Handler,Default_Handler

.weak MSC_Handler
.thumb_set MSC_Handler,Default_Handler

.weak AES_Handler
.thumb_set AES_Handler,Default_Handler

.weak USART_0_RX_Handler
.thumb_set USART_0_RX_Handler,Default_Handler

.weak USART_0_TX_Handler
.thumb_set USART_0_TX_Handler,Default_Handler

.weak USB_Handler
.thumb_set USB_Handler,Default_Handler

.weak TIMER_2_Handler
.thumb_set TIMER_2_Handler,Default_Handler


    .end
