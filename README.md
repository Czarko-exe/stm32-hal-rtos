# stm32-hal-rtos

STM32 projects on the **STM32F446RE** (NUCLEO-F446RE) written with **ST HAL** and, in the next stage, **FreeRTOS**.

This repository continues [stm32-basics](https://github.com/Czarko-exe/stm32-basics), where every peripheral was driven directly through registers. Here the same application is first rebuilt with HAL and compared with the register-level version, and then becomes the base for FreeRTOS work.

## Projects

| Folder | Topic |
|---|---|
| 01-oled-temperature-hal | BME280 temperature on an SSD1306 OLED, rewritten with HAL (I2C, SPI + DMA), compared below with `stm32-basics/23-cmsis` |

Planned: FreeRTOS (tasks, queues, semaphores, mutexes), a weather station split into BME280 / OLED / UART tasks communicating through queues, C unit tests, CMake and CI building the firmware.

## Hardware and pinout

NUCLEO-F446RE, BME280 breakout (I2C, address 0x76), Waveshare 0.96" SSD1306 OLED (4-wire SPI).

| Pin | Function |
|---|---|
| PB8 / PB9 | I2C1 SCL / SDA (AF4, open-drain) - BME280 |
| PB3 / PB5 | SPI1 SCK / MOSI (AF5) - OLED CLK / DIN |
| PA10 / PB4 / PB10 | OLED CS / DC / RES (GPIO outputs) |

## Tools

- STM32CubeMX (standalone) for peripheral configuration and code generation
- STM32CubeIDE 2.2 for building and debugging (since CubeIDE 2.0 CubeMX is no longer built in, so the `.ioc` file is opened in standalone CubeMX)

To build a project: in STM32CubeIDE choose **File → Import → Existing Projects into Workspace**, select the project folder (do not copy it into the workspace), then **Project → Clean** and **Build**.