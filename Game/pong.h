#ifndef PONG_H_
#define PONG_H_

#include <stdint.h>

void Pong_Init(void);
void Pong_Update(uint8_t btn_up, uint8_t btn_down);
void Pong_Render(void);

#endif /* PONG_H_ */
