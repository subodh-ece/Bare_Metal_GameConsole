# Bare Metal Game Console

This is a game console which currently supports the Retro Pong game. All the drivers for this console were built using bare-metal programming (no HAL used!!) which is basically talking directly to the registers and bits of the MCU.

Some key purposes of this project were :

- It successfully bypassed the use of Hardware Abstraction Layer (HAL) ensuring only the required function, libraries and variables were there, thus reducing bloat and saving memory.
- It is also avoided FPU initialization and floating-point math by sticking purely to integer arithmetic.

## Demo

Insert gif or link to demo

## Hardware Stack

- STM32F401RE Nucleo-64 Development Board
- SSD1306 0.96" I2C OLED Display
- 2 Tactile Push Buttons
- Jumper Wires
- Breadboard

## Software Stack

- STM32CubeIDE
- On-Board STLINK Debugger

## Docuementation Used

- [STM32F401RE Nucleo-64 Refernce Manual](https://www.st.com/resource/en/reference_manual/rm0368-stm32f401xbc-and-stm32f401xde-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)
- [ARM Coretx M4 Datasheet](https://www.st.com/resource/en/datasheet/stm32f401re.pdf)
- [SSD1306 OLED Datasheet](https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf)

## Pinout Used

- PA0 → UP button (Input, internal pull-up, active-low to GND)

- PA1 → DOWN button (Input, internal pull-up, active-low to GND)

- PB8 → OLED SCL (I2C1_SCL, AF4, open-drain)

- PB9 → OLED SDA (I2C1_SDA, AF4, open-drain)

- PA5 → Onboard debug LED (for testing/debugging)

- 3V3 / GND → Power rails

NOTE: NO external pull-up resistor is needed, internal pull-up resistors are used.

### Software Architecture

```mermaid
flowchart TB
    subgraph APP["Application Entry Point (currently inside gpio.c)"]
        LOOP["main() Super-Loop<br/>Init → Poll Buttons → 33 ms Frame Gate"]
    end

    subgraph GAME["Game/ — Hardware-Agnostic Logic"]
        PONG["pong.h / pong.c<br/>Ball Physics · Collisions · AI · 3×5 Font<br/>Pong_Init() · Pong_Update() · Pong_Render()"]
    end

    subgraph BSP["BSP/ — Zero-HAL Bare-Metal Drivers"]
        GPIO["gpio_driver.h / gpio.c<br/>RCC Clocks · MODER · PUPDR · AFRH"]
        SYS["systick.h / systick.c<br/>1 ms SysTick_Handler · ms_ticks"]
        BTN["buttons.h / buttons.c<br/>Non-Blocking 20 ms Debounce<br/>Button_Read()"]
        DISP["ssd1306.h / ssd1306.c<br/>1 KB SRAM Framebuffer<br/>ClearBuffer · DrawPixel · UpdateScreen"]
        I2C["i2c_driver.h / i2c_driver.c<br/>100 kHz Master-TX Polling<br/>I2C_WriteByte()"]
    end

    subgraph HW["Hardware (STM32F401RE Nucleo-64)"]
        CORE["ARM Cortex-M4 Core<br/>16 MHz HSI · SysTick (0xE000E010)"]
        BTNS["2× Push Buttons<br/>PA0 (UP) · PA1 (DOWN)<br/>Active-Low to GND"]
        I2CPER["I2C1 Peripheral<br/>PB8 (SCL) · PB9 (SDA)<br/>AF4 · Open-Drain"]
        OLED["0.96-inch SSD1306 OLED<br/>128×64 · Addr: 0x3C · 3.3V"]
    end

    %% Core & Input flow
    CORE -->|"1 ms Interrupt"| SYS
    SYS -->|"SysTick_GetTicks()"| BTN
    SYS -->|"SysTick_GetTicks()"| LOOP
    GPIO -->|"Input + Pull-Up"| BTNS
    BTNS -->|"GPIOA->IDR"| BTN
    BTN -->|"up, down (0/1)"| LOOP

    %% Game & Display flow
    LOOP -->|"Pong_Update(up, down)"| PONG
    LOOP -->|"Pong_Render()"| PONG
    PONG -->|"Pixel / Frame API"| DISP
    DISP -->|"0x00 Cmd / 0x40 Data"| I2C
    GPIO -->|"AF4 Open-Drain Mux"| I2CPER
    I2C -->|"SR1 / SR2 / DR / CR1"| I2CPER
    I2CPER -->|"I2C Bus"| OLED

    %% Contrast-safe styling for GitHub Light & Dark themes
    classDef app fill:#4a1d6b,stroke:#c084fc,stroke-width:1.5px,color:#fff;
    classDef game fill:#1e3a8a,stroke:#60a5fa,stroke-width:1.5px,color:#fff;
    classDef bsp fill:#064e3b,stroke:#34d399,stroke-width:1.5px,color:#fff;
    classDef hw fill:#334155,stroke:#94a3b8,stroke-width:1.5px,color:#fff;

    class LOOP app;
    class PONG game;
    class GPIO,SYS,BTN,DISP,I2C bsp;
    class CORE,BTNS,I2CPER,OLED hw;
```

## Technical Highlights

- __RCC Clock Gating__ : This register writes directly to the AHB1 and APB1 Communication Bus to enable the clock of GPIOA, GPIOB, I2C1.
- __I2C1 Driver__ : The I2C1 driver has a standard polling rate of 100kHz (transmission only)
- __SSD1306 Display Driver__ : The 128x64 OLED screen has 1024 bytes of framebuffer for smooth FPS , pixel draw and screen update method .
- __Timing and Input__ : The game has a SysTick of 1ms implemented using the internal clock of ARM Cortex M4.
  It also consists of Button Debouncing/Non-debouncing and gated frame updates to ensure a smooth experience.

## Debugging Notes

- Clearing the I²C ADDR flag by reading SR1 followed by SR2 (and computing CCR/TRISE from fPCLK1).

- Clearing MODER bits (&= ~) before setting them because GPIOA/GPIOB have non-zero reset values (0xA800 0000 / 0x0000 0280) for SWD debug pins (PA13/PA14).

- Enabling the internal charge pump (0x8D, 0x14) so pixels receive panel driving voltage and actually light up.

- Using "volatile" keyword was necessary in register structs and Game ticks because the processor might load the old value from the cache, in order to fetch the latest data.

## Screenshots

![App Screenshot](https://dummyimage.com/468x300?text=App+Screenshot+Here)
