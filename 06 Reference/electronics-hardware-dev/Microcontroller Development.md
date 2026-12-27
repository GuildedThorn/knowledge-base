---
summary: "Starter track for microcontroller development across ESP32, RP2040, STM32, and AVR platforms."
status: planned
tags: [reference, electronics, microcontrollers, firmware, embedded]
---

## Purpose

Document microcontroller development workflows, board selection, firmware tooling, and project patterns.

## Current State

- No MCU development field documented in the vault.
- Related signal: `arduino` and `arduino-ide` are installed on `nixos`, and `~/Arduino` exists (see [[10 Hobbies/3D Printing and Fabrication|3D Printing and Fabrication]]).

## Key Topics

- **Platforms**: ESP32/ESP8266 (Wi-Fi/BLE), RP2040/Pico (PIO, low cost), STM32 (ARM Cortex-M ecosystem), AVR (simple/Arduino-class).
- **Firmware basics**: GPIO, timers, PWM, ADC, interrupts, UART/SPI/I2C, watchdogs.
- **Tooling**: Arduino framework, PlatformIO, ESP-IDF, Pico SDK, STM32Cube/HAL, bare-metal toolchains.
- **Workflow**: board bring-up, flashing, serial logging, debugging, power budgeting.
- **Project hygiene**: pin maps, versioned firmware, reproducible builds, hardware revisions.

## Starter Workflow

1. Pick board by constraints: IO, wireless, power, peripherals, cost, toolchain.
2. Bring up blink/serial/UART first.
3. Add one peripheral at a time and log behavior.
4. Document pinout, power, firmware version, and flashing steps.

## Related

- [[06 Reference/electronics-hardware-dev/electronics-hardware-dev-index|Electronics & Hardware Development - Index]]
- [[06 Reference/electronics-hardware-dev/Embedded Debugging and Toolchains|Embedded Debugging and Toolchains]]
- [[06 Reference/programming-languages/c99/c99-index|C99 - Learning Guide]]
- [[10 Hobbies/Soldering|Soldering]]
