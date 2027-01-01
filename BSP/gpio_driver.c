#include "gpio_driver.h"
#include "i2c_driver.h"
#include "ssd1306.h"
#include "systick.h"
#include "buttons.h"
#include "pong.h"

int main(void) {
    /* 1. Enable GPIOA (Bit 0) & GPIOB (Bit 1) clocks */
    RCC_AHB1ENR |= (1U << 0) | (1U << 1);

    /* 2. PA5 (onboard LED LD2): Output mode (01) */
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);

    /* 3. PA0 (UP) & PA1 (DOWN): Input mode (00) + internal Pull-up (01) */
    GPIOA->MODER &= ~((3U << 0) | (3U << 2));
    GPIOA->PUPDR &= ~((3U << 0) | (3U << 2));
    GPIOA->PUPDR |=  ((1U << 0) | (1U << 2));

    /* 4. PB8 (I2C1_SCL) & PB9 (I2C1_SDA): AF4, Open-Drain, Very High Speed, Pull-up */
    GPIOB->MODER   &= ~((3U << 16) | (3U << 18));
    GPIOB->MODER   |=  ((2U << 16) | (2U << 18));
    GPIOB->OTYPER  |=  ((1U << 8)  | (1U << 9));
    GPIOB->OSPEEDR |=  ((3U << 16) | (3U << 18));
    GPIOB->PUPDR   &= ~((3U << 16) | (3U << 18));
    GPIOB->PUPDR   |=  ((1U << 16) | (1U << 18));
    GPIOB->AFR[1]  &= ~((0xFU << 0) | (0xFU << 4));
    GPIOB->AFR[1]  |=  ((4U << 0)   | (4U << 4));

    /* 5. Initialize peripherals, timebase, buttons, and Pong */
    SysTick_Init();
    I2C_Init();
    SSD1306_Init();
    Pong_Init();
    Pong_Render();

    Button_t btn_up;
    Button_t btn_down;
    Button_Init(&btn_up, 0U);    /* PA0 */
    Button_Init(&btn_down, 1U);  /* PA1 */

    uint32_t last_frame_ms = SysTick_GetTicks();

    /* 6. Non-blocking game loop */
    while (1) {
        uint8_t up   = Button_Read(&btn_up);
        uint8_t down = Button_Read(&btn_down);

        /* Quick hardware confirmation on onboard LED LD2 (PA5) */
        if (up || down) {
            GPIOA->BSRR = (1U << 5);
        } else {
            GPIOA->BSRR = (1U << (5 + 16));
        }

        uint32_t now = SysTick_GetTicks();
        if ((now - last_frame_ms) >= 33U) {
            last_frame_ms = now;
            Pong_Update(up, down);
            Pong_Render();
        }
    }
}
