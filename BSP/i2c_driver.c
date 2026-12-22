#include "i2c_driver.h"
#include <stdint.h>
void I2C_Init(void){

	RCC_APB1ENR |= (1U << 21);

	I2C1->CR1 |= (1U << 15);
	I2C1->CR1 &= ~(1U << 15);

	I2C1->CR2 &= ~(63U << 0);
	I2C1->CR2 |= (16U << 0);

	I2C1->CCR &= ~(1U << 15);

	I2C1->CCR &= ~(0xFFFU << 0);
	I2C1->CCR |= (80U << 0);

	I2C1->TRISE &= ~(63U << 0);
	I2C1->TRISE |= (17U << 0);

	I2C1->CR1 |= (1U << 0);
}
void I2C_WriteByte(uint8_t dev_addr, uint8_t reg_addr, uint8_t data){
	while (I2C1->SR2 & (1U << 1));

	I2C1->CR1 |= (1U << 8);
	while (!(I2C1->SR1 & (1U << 0)));

	I2C1->DR = (uint32_t)(dev_addr << 1);
	while(!(I2C1->SR1 & (1U << 1)));

	(void)I2C1->SR1;
	(void)I2C1->SR2;

	while(!(I2C1->Sr1 & (1U << 7)));
	I2C1->DR = reg_addr;

	while(!(I2C1->Sr1 & (1U << 7)));
	I2C1->DR = data;

	while(!(I2C1->SR1 & (1U << 2)));
	I2C1->CR1 |= (1U << 9);
}
