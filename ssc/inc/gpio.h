/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

#ifndef _GPIO_H_
#define _GPIO_H_

/********** Header Inclusion *************************************************/

/********** Data Types *******************************************************/

typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned long      uint32_t;
typedef unsigned long long uint64_t;

typedef struct gpio_tag
{
    volatile uint32_t CTRL;
    volatile uint32_t MODEL;
    volatile uint32_t MODEH;
    volatile uint32_t DOUT;
    volatile uint32_t DOUTSET;
    volatile uint32_t DOUTCLEAR;
    volatile uint32_t DOUTTGL;
    volatile uint32_t DIN;
    volatile uint32_t PINLOCKN;
} gpio_type;

typedef enum
{
    PIN_0 = 0,
    PIN_1,
    PIN_2,
    PIN_3,
    PIN_4,
    PIN_5,
    PIN_6,
    PIN_7,
    PIN_8,
    PIN_9,
    PIN_10,
    PIN_11,
    PIN_12,
    PIN_13,
    PIN_14,
    PIN_15,
    INVALID_PIN_NUM
} gpio_pin_num_type;

typedef enum
{
    STANDARD_MODE = 0,
    LOWEST_MODE,
    HIGH_MODE,
    LOW_MODE,
    INVALID_DRIVE_MODE
} gpio_drive_mode_type;

typedef enum
{
    DISABLED = 0,
    INPUT,
    INPUT_PULL,
    INPUT_PULL_FILTER,
    PUSH_PULL,
    PUSH_PULL_DRIVE,
    WIRED_OR,
    WIRED_OR_PULL_DOWN,
    WIRED_AND,
    WIRED_AND_FILTER,
    WIRED_AND_PULL_UP,
    WIRED_AND_PULL_UP_FILTER,
    WIRED_AND_DRIVE,
    WIRED_AND_DRIVE_FILTER,
    WIRED_AND_DRIVE_PULL_UP,
    WIRED_AND_DRIVE_PULL_UP_FILTER,
    INVALID_MODE

} gpio_mode_type;

typedef enum
{
    GPIO_NO_ERROR = 0,
    GPIO_DRIVER_MODE_ERROR,
    GPIO_INVALID_MODE_ERROR,
    GPIO_INVALID_PIN_ERROR,
    GPIO_INVALID_LEVEL_ERROR

} gpio_error_type;

typedef struct gpio_pin_tag
{
    gpio_type *port;
    gpio_pin_num_type num;
    uint8_t dir;
    gpio_drive_mode_type drive_mode;
    gpio_mode_type mode;
} gpio_pin_type;

typedef enum 
{
    GPIO_LOW = 0,
    GPIO_HIGH,
    Invalid_level
} gpio_pin_level_type;

#define GPIO_BASE          (0x40006000UL)
#define GPIO_PA            ((gpio_type*)(GPIO_BASE + 0x00000000UL))
#define GPIO_PB            ((gpio_type*)(GPIO_BASE + 0x00000024UL))
#define GPIO_PC            ((gpio_type*)(GPIO_BASE + 0x00000048UL))
#define GPIO_PD            ((gpio_type*)(GPIO_BASE + 0x0000006CUL))
#define GPIO_PE            ((gpio_type*)(GPIO_BASE + 0x00000090UL))
#define GPIO_PF            ((gpio_type*)(GPIO_BASE + 0x000000B4UL))
#define GPIO_UNLOCK        (*((volatile uint32_t*) (GPIO_BASE + 0x00000128UL)))

#define GPIO_DIR_IN        ((uint8_t)0)
#define GPIO_DIR_OUT       ((uint8_t)1)



#define GPIO_DRIVER_MODE_MASK_STANDARD          (0x00UL << 0UL)
#define GPIO_DRIVER_MODE_MASK_LOWEST            (0x01UL << 0UL)
#define GPIO_DRIVER_MODE_MASK_HIGH              (0x02UL << 0UL)
#define GPIO_DRIVER_MODE_MASK_LOW               (0x03UL << 0UL)


#define DISABLED_MODE_MASK                                (0x01UL << 0UL)
#define INPUT_MODE_MASK                                   (0x02UL << 0UL)
#define INPUT_PULL_MODE_MASK                              (0x03UL << 0UL)
#define INPUT_PULL_FILTER_MODE_MASK                       (0x04UL << 0UL)
#define PUSH_PULL_MODE_MASK                               (0x05UL << 0UL)
#define PUSH_PULL_DRIVE_MODE_MASK                         (0x06UL << 0UL)
#define WIRED_OR_MODE_MASK                                (0x07UL << 0UL)
#define WIRED_OR_PULL_DOWN_MODE_MASK                      (0x08UL << 0UL)
#define WIRED_AND_MODE_MASK                               (0x09UL << 0UL)
#define WIRED_AND_FILTER_MODE_MASK                        (0x10UL << 0UL)
#define WIRED_AND_PULL_UP_MODE_MASK                       (0x11UL << 0UL)
#define WIRED_AND_PULL_UP_FILTER_MODE_MASK                (0x12UL << 0UL)
#define WIRED_AND_DRIVE_MODE_MASK                         (0x13UL << 0UL)
#define WIRED_AND_DRIVE_FILTER_MODE_MASK                  (0x14UL << 0UL)
#define WIRED_AND_DRIVE_PULL_UP_MODE_MASK                 (0x15UL << 0UL) 
#define WIRED_AND_DRIVE_PULL_UP_FILTER_MODE_MASK          (0x16UL << 0UL)

extern gpio_pin_type gpio_config[3U];

/********** External APIs ****************************************************/

extern uint8_t Gpio_InitPin(gpio_pin_type * const pin);
extern gpio_error_type Gpio_write(gpio_pin_type * const pin, uint8_t level);
extern gpio_error_type Gpio_toggle (gpio_type * const port ,gpio_pin_num_type const pin);

#endif /* End of #ifndef _GPIO_H_ */