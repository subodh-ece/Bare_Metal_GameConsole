#ifndef GPIO_H_
#define GPIO_H_
#include <stdint.h>
#define GPIOA_BADDR 0x40020000UL
#define GPIOB_BADDR 0x40020400UL
#define GPIO_RCC 0x40023800UL
#define RCC_AHB1OFF 0x30U
#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_AHB1OFF + GPIO_RCC))
//#define GPIO_BSRR 0x18U
//#define GPIO_MODER 0x00U
//#define GPIO_PUPDR 0x0CU
//#define GPIO_IDR 0x10U
//#define GPIO_ODR 0x14U
typedef struct{
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFR[2];
}GPIO_RegDef_t;


#define GPIOA ((GPIO_RegDef_t *)GPIOA_BADDR)
#define GPIOB ((GPIO_RegDef_t *)GPIOB_BADDR)

#endif
