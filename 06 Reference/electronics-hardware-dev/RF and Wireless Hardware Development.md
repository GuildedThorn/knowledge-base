---
summary: "Starter track for RF and wireless hardware development, from modules and antennas to testing."
status: planned
tags: [reference, electronics, rf, wireless, hardware]
---

## Purpose

Document RF and wireless hardware development beyond SDR listening, including modules, antennas, and design considerations.

## Current State

- No RF/wireless hardware development field documented.
- Related signals: HackRF/RTL-SDR and amateur radio/SDR hobby notes exist; no transmit/module/antenna design dev track.

## Key Topics

- **Wireless stacks/modules**: LoRa, BLE, Wi-Fi, Zigbee/Thread, sub-GHz radios, cellular modules.
- **RF basics**: impedance, matching, antennas, feedlines, RSSI/SNR, link budgets.
- **Design concerns**: grounding, PCB antenna keepouts, filtering, shielding, regulatory/certification awareness.
- **Testing**: SDR-based observation, spectrum analysis, range testing, packet/error logging.
- **Integration**: MCU radio peripherals, gateways, MQTT/serial bridges, power management.

## Starter Workflow

1. Define range, bandwidth, power, and regulatory constraints.
2. Start with known-good modules/dev boards before custom RF layout.
3. Validate antenna placement and power supply noise.
4. Log RF metrics and packet behavior during field tests.

## Related

- [[06 Reference/electronics-hardware-dev/electronics-hardware-dev-index|Electronics & Hardware Development - Index]]
- [[10 Hobbies/Amateur Radio and SDR|Amateur Radio and SDR]]
- [[06 Reference/electronics-hardware-dev/Microcontroller Development|Microcontroller Development]]
