#include "buttons.h"
#include "gpio_driver.h"
#include "systick.h"

void Button_Init(Button_t *btn, uint8_t pin){
	btn->pin = pin;
	btn->stable_state = 0U;
	btn->last_raw = 0U;
	btn->last_change_ms = 0U;
}

uint8_t Button_Read(Button_t *btn){
	uint8_t raw = !(GPIOA->IDR & (1U << btn->pin));
	uint32_t now = SysTick_GetTicks();
	if (raw != btn->last_raw) {
		btn->last_change_ms = now;
		btn->last_raw = raw;
	}

	if (raw != btn->stable_state && (now - btn->last_change_ms) >= DEBOUNCE_MS){
		btn->stable_state = raw;
	}
	return btn->stable_state;
}
