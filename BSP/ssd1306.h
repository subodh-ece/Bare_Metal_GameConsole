#ifndef SSD1306_H_
#define SSD1306_H_
#include <stdint.h>
#define SSD1306_I2C_ADDR 0x3CUL
#define SSD1306_WIDTH 128UL
#define SSD1306_HEIGHT 64UL
#define SSD1306_CMD 0x00UL
#define SSD1306_DATA 0x40UL

void SSD1306_Init(void);
void SSD1306_Fill(uint8_t pattern);
#endif
