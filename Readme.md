# STM32 Bare-Metal GPIO Control

Project Overview
Implemented GPIO control on the STM32F103C8T6 (Blue Pill) using direct memory-mapped register access in C.

The application demonstrates:
- Peripheral clock enable using RCC.
- GPIO output configuration.
- GPIO input configuration with internal pull-up.
- LED control through direct register manipulation.
- Time delays using the ARM Cortex-M3 SysTick timer.

No HAL or Arduino libraries were used.

Register Reference

| Register | Memory Address | Purpose |
|---|---|---|
| RCC_APB2ENR | 0x40021018 | Enables GPIO peripheral clocks |
| GPIOC_CRH | 0x40011004 | Configures GPIOC pins 8–15 |
| GPIOA_CRL | 0x40010800 | Configures GPIOA pins 0–7 |
| SysTick_CTRL | 0xE000E010 | SysTick control and status |
| SysTick_LOAD | 0xE000E014 | Reload value |
| SysTick_VAL | 0xE000E018 | Current counter value |
| SysTick_CALIB | 0xE000E01C | Calibration value |

## Technologies
- STM32F103C8T6
- Embedded C
- Memory-mapped register programming
- ARM Cortex-M3
- Wokwi Simulator

## Learning Outcomes
- Understanding peripheral register addresses.
- Configuring GPIO pins through CRL and CRH registers.
- Performing bitwise register operations.
- Understanding clock gating.
- Implementing delays using SysTick.
