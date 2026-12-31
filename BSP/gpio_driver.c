#include "gpio_driver.h"
#include "i2c_driver.h"
#include "ssd1306.h"
void delay_ms(uint32_t ms);
int main(){

	RCC_AHB1ENR |= (1U<<0); //clock of gpioa enabled

	GPIOA->MODER &= ~(3U << 10); // sets the PA5 to output mode
	GPIOA->MODER |=  (1U << 10);

	GPIOA->MODER &= ~(3U << 2); //set PA0 and PA1to input mode
	GPIOA->MODER |= (3U << 2);

	GPIOA->PUPDR &= ~(3U << 0); // clear for PA0
	GPIOA->PUPDR |= (1U << 0); // set to 01 - pull up

	GPIOA->PUPDR &= ~(3U << 2); // same for PA1
	GPIOA->PUPDR |= (1U << 2);


	RCC_AHB1ENR |= (1U << 1) ;

	GPIOB->MODER &= ~(3U << 16); //setting PB8 to AF mode
	GPIOB->MODER |= (1U << 17);

	GPIOB->MODER &= ~(3U << 18); //setting PB9 to AF mode
	GPIOB->MODER |= (1U << 19);

	GPIOB->OTYPER |= (1U << 8) | (1U << 9);

	GPIOB->OSPEEDR |= (3U << 16) | (3U << 18) ;

	GPIOB->PUPDR &= ~((3U << 16) | (3U << 18));
	GPIOB->PUPDR |=  ((1U << 16) | (1U << 18));

	GPIOB->AFR[1] &= ~((0xFU << 0) | (0XFU << 4));
	GPIOB->AFR[1] |= (4U << 0) | (4U << 4);
I2C_Init();
SSD1306_Init();
SSD1306_Fill(0xFF);
	while(1){
		if ( !(GPIOA->IDR & (1U << 0)) || !(GPIOA->IDR & (1U << 1)) ) {
					GPIOA->BSRR = (1U << 5);        /* LED ON */
				} else {
					GPIOA->BSRR = (1U << (5 + 16)); /* LED OFF */
				}
			}
	return 0;
}
void delay_ms(uint32_t ms) {
	    for (volatile uint32_t i = 0; i < ms * 1600; i++) {
	    	__asm__("nop");
	    }
	}
