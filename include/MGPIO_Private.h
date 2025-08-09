
#ifndef MGPIO_PRIVATE_H
#define MGPIO_PRIVATE_H
#include "STD_TYPES.h"
#define GPIOA_BASE_ADDRESS       (0x40020000)
#define GPIOB_BASE_ADDRESS       (0x40020400)
#define GPIOC_BASE_ADDRESS       (0x40020800)
#define GPIO_MODE_INPUT       0x00
#define GPIO_MODE_OUTPUT      0x01
//#define GPIO_MODE_ALTERNATE   0x02
#define GPIO_MODE_ANALOG      0x03
typedef struct{
	u32 MODER;
	u32 OTYPER;
	u32 OSPEEDER;
	u32 PUPDR;
    u32 IDR;
	u32 ODR;
	u32 BSRR;
	u32 LCKR;
	u32 AFRL;
	u32 AFRH;
}GPIO_t;

#define GPIOA      ((volatile GPIO_t*)GPIOA_BASE_ADDRESS)
#define GPIOB      ((volatile GPIO_t*)GPIOB_BASE_ADDRESS)
#define GPIOC      ((volatile GPIO_t*)GPIOC_BASE_ADDRESS)

#define MUSK   3
#define ALT_MUSK   15


#endif
