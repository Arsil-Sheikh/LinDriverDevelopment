/******************************************************************************
* FILENAME :
* DESCRIPTION :
*
* NOTES :
*
* AUTHOR : Muhammad Arslan Nasir
******************************************************************************/

/********** Header Inclusion *************************************************/
#include "gpio.h"

/********** API's Implementation *********************************************/

static gpio_error_type Gpio_Drive_Mode_Set (gpio_type *port, const gpio_drive_mode_type driveMode)
{
    if(driveMode < INVALID_DRIVE_MODE)
    {
        /* drive speed is 2 bit long field in ctrl
         * register so we cleared both bits here.
         */
        port->CTRL &= ~GPIO_DRIVER_MODE_MASK_LOW;

        switch(driveMode)
        {
            case HIGH_MODE:
                port->CTRL |= GPIO_DRIVER_MODE_MASK_HIGH;
                break;

            case LOW_MODE:
                port->CTRL |= GPIO_DRIVER_MODE_MASK_LOW;
                break;

            case STANDARD_MODE:
                port->CTRL |= GPIO_DRIVER_MODE_MASK_STANDARD;
                break;

            case LOWEST_MODE:
                port->CTRL |= GPIO_DRIVER_MODE_MASK_LOWEST;
                break;

            default:
                /*empty*/
                break;  
        }
    }
    else
    {
        return INVALID_DRIVE_MODE;
    }

    return GPIO_NO_ERROR;
}

static void Gpio_DisabledMode(gpio_type * const port , const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((DISABLED_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((DISABLED_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_InputMode(gpio_type * const port , const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((INPUT_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((INPUT_MODE_MASK) << ((pin - 8)<< 2));
    }
}

static void Gpio_InputPull(gpio_type * const port , const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((INPUT_PULL_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((INPUT_PULL_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_InputPullFilterMode(gpio_type * const port , const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((INPUT_PULL_FILTER_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((INPUT_PULL_FILTER_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_PushPullMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((PUSH_PULL_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((PUSH_PULL_MODE_MASK) << ((pin-8) << 2));
    }
}

static void Gpio_PushPullDriveMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((PUSH_PULL_DRIVE_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((PUSH_PULL_DRIVE_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredOrMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_OR_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_OR_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredOrPullDownMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_OR_PULL_DOWN_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_OR_PULL_DOWN_MODE_MASK) << ((pin - 8)<< 2));
    }
}

static void Gpio_WiredAndMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredAndFilterMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_FILTER_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_FILTER_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredAndPullUpMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_PULL_UP_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_PULL_UP_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredAndPullUpFilterMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_PULL_UP_FILTER_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_PULL_UP_FILTER_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredAndDriveMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_DRIVE_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_DRIVE_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredAndDriveFilterMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_DRIVE_FILTER_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_DRIVE_FILTER_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredAndDrivePullUpMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_DRIVE_PULL_UP_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_DRIVE_PULL_UP_MODE_MASK) << ((pin - 8) << 2));
    }
}

static void Gpio_WiredAndDrivePullUpFilterMode(gpio_type * const port ,const gpio_pin_num_type pin)
{
    if(pin < PIN_8)
    {
        port->MODEL &= ~(0xFUL << (pin << 2));
        port->MODEL |= ((WIRED_AND_DRIVE_PULL_UP_FILTER_MODE_MASK) << (pin << 2));
    }
    else
    {
        port->MODEH &= ~(0xFUL << ((pin - 8) << 2));
        port->MODEH |= ((WIRED_AND_DRIVE_PULL_UP_FILTER_MODE_MASK) << ((pin - 8) << 2));
    }
}

static gpio_error_type Gpio_Mode_Set(gpio_type * const port ,const gpio_mode_type mode ,const gpio_pin_num_type pin)
{
    if(mode < INVALID_MODE)
    {
        if(pin < INVALID_PIN_NUM)
        {
            switch(mode)
            {
                case DISABLED:
                    Gpio_DisabledMode(port , pin);
                    break;
                case INPUT:
                    Gpio_InputMode(port , pin);
                    break;
                case INPUT_PULL:
                    Gpio_InputPull(port , pin);
                    break;
                case INPUT_PULL_FILTER:
                    Gpio_InputPullFilterMode(port , pin);
                    break;
                case PUSH_PULL:
                    Gpio_PushPullMode(port , pin);
                    break;
                case PUSH_PULL_DRIVE:
                    Gpio_PushPullDriveMode(port , pin);
                    break;
                case WIRED_OR:
                    Gpio_WiredOrMode(port , pin);
                    break;
                case WIRED_OR_PULL_DOWN:
                    Gpio_WiredOrPullDownMode(port , pin);
                    break;
                case WIRED_AND:
                    Gpio_WiredAndMode(port , pin);
                    break;
                case WIRED_AND_FILTER:
                    Gpio_WiredAndFilterMode(port , pin);
                    break;
                case WIRED_AND_PULL_UP:
                    Gpio_WiredAndPullUpMode(port , pin);
                    break;
                case WIRED_AND_PULL_UP_FILTER:
                    Gpio_WiredAndPullUpFilterMode(port , pin);
                    break;
                case WIRED_AND_DRIVE:
                    Gpio_WiredAndDriveMode(port , pin);
                    break;
                case WIRED_AND_DRIVE_FILTER:
                    Gpio_WiredAndDriveFilterMode(port , pin);
                    break;
                case WIRED_AND_DRIVE_PULL_UP:
                    Gpio_WiredAndDrivePullUpMode(port , pin);
                    break;
                case WIRED_AND_DRIVE_PULL_UP_FILTER:
                    Gpio_WiredAndDrivePullUpFilterMode(port , pin);
                    break;
                default:
                    /* empty */
                    break;
            }
        }
        else
        {
            /*pin number is wrong*/
            return GPIO_INVALID_PIN_ERROR;
        }
        /*mode is wrong*/
        return GPIO_NO_ERROR;
    }
    else
    {
        return GPIO_INVALID_MODE_ERROR;
    }
}

uint8_t Gpio_InitPin(gpio_pin_type *pin)
{
    Gpio_Drive_Mode_Set(pin->port, pin->drive_mode);
    Gpio_Mode_Set(pin->port, pin->mode, pin->num);

    return GPIO_NO_ERROR;
}

gpio_error_type Gpio_write(gpio_pin_type * const pin,const uint8_t level)
{
    if(level < Invalid_level)
    {
        switch(level)
        {
            case GPIO_HIGH:
                pin->port->DOUTSET |= (1UL << pin->num);
                break;
            case GPIO_LOW:
                pin->port->DOUTCLEAR |= (1UL << pin->num);
                break;
             default:
                /*empty*/
                break;
        }
        return GPIO_NO_ERROR;
    }
    else
    {
        return GPIO_INVALID_LEVEL_ERROR;
    }
}

gpio_error_type Gpio_toggle (gpio_type * const port ,gpio_pin_num_type const pin)
{
    if(pin < INVALID_PIN_NUM)
    {
        port->DOUTTGL |= (1UL << pin);

        return GPIO_NO_ERROR;
    }
    else
    {
        return GPIO_INVALID_PIN_ERROR;
    }
}