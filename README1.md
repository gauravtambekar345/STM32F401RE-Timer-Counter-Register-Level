# STM32F401RE Timer Counter using Register-Level Programming

## Overview

This project demonstrates how to configure and use Timer 1 (TIM1) on the STM32F401RE microcontroller using bare-metal register-level programming.

The timer continuously counts from 0 to 65535 while the current counter value and the configured prescaler are displayed on a 16×2 LCD.

No STM32 HAL timer functions were used.

---

## Features

- Bare-metal register-level programming
- Custom LCD driver written from scratch
- TIM1 configured using peripheral registers
- Configurable prescaler
- Real-time counter display
- 16-bit timer operation

---

## Hardware

- STM32F401RE
- 16×2 LCD
- Proteus Simulation

---

## Registers Used

- RCC_APB2ENR
- TIM1_PSC
- TIM1_ARR
- TIM1_CNT
- TIM1_CR1
- TIM1_EGR

---

## Working Principle

1. Enable TIM1 clock.
2. Configure the timer prescaler.
3. Set the Auto Reload Register.
4. Generate an update event.
5. Enable the timer.
6. Read the CNT register continuously.
7. Display the count on the LCD.


## Author

Gaurav Tambekar