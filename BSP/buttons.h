#ifndef BUTTONS_H_
#define BUTTONS_H_
#include <stdint.h>
#define DEBOUNCE_MS 20U
typedef struct {
	uint8_t pin ; //gpioA pin number
	uint8_t stable_state; //accepted state
	uint8_t last_raw ; //previous raw reading
	uint32_t last_change_ms ; //tick timestamp when raw last changed
}Button_t;

void Button_Init(Button_t *btn , uint8_t pin);

uint8_t Button_Read(Button_t *btn);

#endif
