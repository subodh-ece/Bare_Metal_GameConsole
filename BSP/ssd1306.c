#include "ssd1306.h"
#include "i2c_driver.h"
static uint8_t framebuffer[SSD1306_WIDTH * (SSD1306_HEIGHT / 8)];
static void SSD1306_WriteCmd(uint8_t cmd){
I2C_WriteByte(SSD1306_I2C_ADDR, SSD1306_CMD, cmd);
}

static void SSD1306_WriteData(uint8_t data){
I2C_WriteByte(SSD1306_I2C_ADDR, SSD1306_DATA, data);
}

void SSD1306_Init(void){
		SSD1306_WriteCmd(0xAE);
		SSD1306_WriteCmd(0xA8);
		SSD1306_WriteCmd(0x3F);
		SSD1306_WriteCmd(0xD3);
		SSD1306_WriteCmd(0x00);
		SSD1306_WriteCmd(0x40);
		SSD1306_WriteCmd(0xA1);
		SSD1306_WriteCmd(0xC8);
		SSD1306_WriteCmd(0xDA);
		SSD1306_WriteCmd(0x12);
		SSD1306_WriteCmd(0x81);
		SSD1306_WriteCmd(0x7F);
		SSD1306_WriteCmd(0xA4);
		SSD1306_WriteCmd(0xA6);
		SSD1306_WriteCmd(0xD5);
		SSD1306_WriteCmd(0x80);
		SSD1306_WriteCmd(0x20);
		SSD1306_WriteCmd(0x00);
		SSD1306_WriteCmd(0x8D);
		SSD1306_WriteCmd(0x14);
		SSD1306_WriteCmd(0xAF);
}

void SSD1306_Fill(uint8_t pattern){
		SSD1306_WriteCmd(0x21);
		SSD1306_WriteCmd(0x00);
		SSD1306_WriteCmd(0x7F);
		SSD1306_WriteCmd(0x22);
		SSD1306_WriteCmd(0x00);
		SSD1306_WriteCmd(0x07);

		for(int i = 0; i<=1023;i++){
			SSD1306_WriteData(pattern);
		}
}

void SSD1306_ClearBuffer(){
	for(uint16_t i=0 ; i <=1023;i++){
		framebuffer[i] = 0x00;
	}
}

void SSD1306_DrawPixel(uint8_t x, uint8_t y, uint8_t color) {
    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) {
        return;
    }

    uint16_t index = x + (y / 8) * SSD1306_WIDTH;

    if (color) {
        framebuffer[index] |= (1U << (y % 8));
    } else {
        framebuffer[index] &= ~(1U << (y % 8));
    }
}

void SSD1306_UpdateScreen(void) {
    SSD1306_WriteCmd(0x21);
    SSD1306_WriteCmd(0x00);
    SSD1306_WriteCmd(0x7F);
    SSD1306_WriteCmd(0x22);
    SSD1306_WriteCmd(0x00);
    SSD1306_WriteCmd(0x07);

    for (uint16_t i = 0; i <= 1023; i++) {
        SSD1306_WriteData(framebuffer[i]);
    }
}
