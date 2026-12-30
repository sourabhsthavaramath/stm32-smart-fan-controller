# STM32 Smart Fan Controller

![C](https://img.shields.io/badge/Language-Embedded%20C-00599C?style=for-the-badge&logo=c&logoColor=white)
![STM32](https://img.shields.io/badge/MCU-STM32F401-03234B?style=for-the-badge)
![HAL](https://img.shields.io/badge/Firmware-STM32%20HAL-blue?style=for-the-badge)
![IDE](https://img.shields.io/badge/IDE-STM32CubeIDE-green?style=for-the-badge)

## Overview

An occupancy-based DC fan controller built on the STM32F401RBT6. Two active-low IR sensors detect the direction of entry and exit through a polled finite state machine (FSM). The current occupancy selects the fan PWM duty cycle. An LM35 temperature sensor provides temperature readings for the LCD, which also displays occupancy, room availability and fan speed.

Temperature is monitored and displayed; the current firmware selects fan speed **only from occupancy**.

## Features

- Bidirectional occupancy detection, limited to 0–10 people
- Four-state FSM with an 800 ms transition timeout
- TIM1 channel 1 PWM with four duty-cycle settings
- LM35 temperature acquisition using 12-bit ADC1
- 4-bit GPIO LCD interface and room-status LEDs
- STM32CubeIDE project and STM32CubeMX configuration included

## System architecture

```mermaid
flowchart LR
    A[IR sensor 1] --> B[Occupancy FSM]
    C[IR sensor 2] --> B
    B --> D[Fan speed selection]
    D --> E[TIM1 PWM]
    E --> F[Motor driver and DC fan]
    B --> G[LCD and status LEDs]
    H[LM35] --> I[ADC1]
    I --> G
    D --> G
```

## Fan speed control

| Occupancy | Fan setting | PWM duty cycle |
|---|---|---|
| 0 | OFF | 0% |
| 1–2 | LOW | 25% |
| 3–5 | MEDIUM | 50% |
| 6–10 | HIGH | 90% |

TIM1 is configured with a 16 MHz timer clock, prescaler of 15 and auto-reload value of 999, giving a nominal 1 kHz PWM frequency.

## Occupancy detection

Sensor 1 followed by sensor 2 indicates entry. Sensor 2 followed by sensor 1 indicates exit. A partial detection expires after the transition timeout, and the FSM waits for both sensors to clear after a completed event.

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> EntryWait: Sensor 1 active
    Idle --> ExitWait: Sensor 2 active
    EntryWait --> WaitClear: Sensor 2 active / increment if below 10
    ExitWait --> WaitClear: Sensor 1 active / decrement if above 0
    EntryWait --> Idle: Timeout
    ExitWait --> Idle: Timeout
    WaitClear --> Idle: Both sensors clear / delay 150 ms
```

## Hardware connections

The following pin assignments are taken from the included firmware and .ioc configuration.

| Signal | STM32 pin | Function |
|---|---|---|
| IR sensor 1 | PA0 | Digital input |
| IR sensor 2 | PA1 | Digital input |
| LM35 output | PC0 | ADC1 channel 10 |
| Fan PWM | PA8 | TIM1 channel 1 |
| LCD D4–D7 | PB0, PB1, PB2, PB3 | 4-bit data bus |
| LCD RS | PB4 | Register select |
| LCD RW | PB5 | Read/write |
| LCD EN | PB8 | Enable |
| Red LED | PB13 | Room status |
| Green LED | PB14 | Room status |
| Buzzer | PB12 | Configured output; not actuated by the current application loop |

Use a suitable motor driver rather than connecting the motor directly to a microcontroller pin. Select compatible signal levels and power supplies for the actual hardware.

## Repository structure

```text
Smart_Fan_Controller/
├── Core/
│   ├── Inc/                     # Application and configuration headers
│   ├── Src/                     # Application and STM32 initialization
│   └── Startup/                 # MCU startup code
├── Drivers/                     # STM32 HAL and CMSIS
├── .settings/                   # CubeIDE project settings
├── .cproject
├── .project
├── .mxproject
├── .gitignore
├── Smart_Fan_Controller.ioc     # STM32CubeMX configuration
├── STM32F401RBTX_FLASH.ld        # Linker script
└── README.md
```

## Application modules

| Source file | Responsibility |
|---|---|
| [main.c](Core/Src/main.c) | Peripheral initialization and application loop |
| [people_counter.c](Core/Src/people_counter.c) | IR polling, FSM and occupancy count |
| [fan_control.c](Core/Src/fan_control.c) | Fan speed selection and PWM compare updates |
| [temperature.c](Core/Src/temperature.c) | ADC acquisition and LM35 conversion |
| [display.c](Core/Src/display.c) | LCD content and room-status LEDs |
| [LCD.c](Core/Src/LCD.c) | Low-level 4-bit LCD driver |

## Build and flash

1. Clone or download the repository.
2. Open STM32CubeIDE and import the existing project from the repository root.
3. Confirm the STM32F401RBT6 target and review the included .ioc configuration. The original firmware package is STM32Cube FW_F4 V1.28.3.
4. Build the project using the IDE.
5. Connect the target board using a compatible SWD programmer/debugger and flash the firmware.
6. Check the LCD, sensor direction detection, room-status LEDs and PWM levels on the connected hardware.

Generated Debug and Release files are excluded from the repository and can be recreated by the IDE.

## Implementation notes

- This implementation uses polling and blocking delays; sensor event capture depends on the application loop timing.
- The 800 ms timeout is evaluated when the FSM is polled.
- Source formatting and documentation have been improved without changing the original firmware logic. The renamed project has not been built or hardware-tested as part of this documentation update.

## Third-party components

The HAL and CMSIS libraries retain their original license files under `Drivers/`. No new project-wide license has been assigned.

## Author

**Sourabh B. Sthavaramath**  
[GitHub](https://github.com/sourabhsthavaramath)
