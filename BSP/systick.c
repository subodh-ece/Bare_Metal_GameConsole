#include "systick.h"
static volatile uint32_t ms_ticks = 0;
void SysTick_Init(void){
	SYSTICK->LOAD = (16000000UL / 1000UL) - 1UL;
	SYSTICK->VAL = 0U;
	SYSTICK->CTRL = (1U << 0) | (1U << 1) | (1U << 2);
}
void SysTick_Handler(void){
	ms_ticks++;
}
uint32_t SysTick_GetTicks(void){
	return ms_ticks;
}
