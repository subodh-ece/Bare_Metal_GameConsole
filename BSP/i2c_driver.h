#ifndef I2C_H_
#define I2C_H_
#include <stdint.h>
#define I2C1_APB1 0x40005400UL
#define RCC_BASE 0x40023800UL
#define RCC_APB1ENR_OFF 0x40U //bit 21 for I2c1
#define RCC_APB1ENR (*(volatile uint32_t*)(RCC_BASE + RCC_APB1ENR_OFF))
typedef struct{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t OAR2;
	volatile uint32_t DR;
	volatile uint32_t SR1;
	volatile uint32_t SR2;
	volatile uint32_t CCR;
	volatile uint32_t TRISE;
	volatile uint32_t FLTR;
}I2C_RegDef_t;
#define I2C1 ((I2C_RegDef_t*)I2C1_APB1)
void I2C_Init(void);
void I2C_WriteByte(uint8_t dev_addr, uint8_t reg_addr, uint8_t data);
#endif
