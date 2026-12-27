---
summary: "Starter track for electronics lab equipment, test/measurement workflows, and bench practices."
status: planned
tags: [reference, electronics, lab, test-measurement, hardware]
---

## Purpose

Document bench equipment, measurement workflows, and safe lab practices for electronics development and repair.

## Current State

- No electronics lab/test-measurement field documented.
- Related signals: soldering/reballing notes exist; SDR and embedded interests imply measurement needs.

## Key Topics

- **Core tools**: digital multimeter, oscilloscope, bench power supply, logic analyzer, function generator.
- **Soldering/rework**: soldering station, hot air, microscope/camera, fume extraction.
- **Debug workflows**: continuity/voltage checks, signal probing, serial decode, power-rail validation.
- **Safety**: ESD control, fuse/current limiting, safe probing, mains isolation awareness.
- **Documentation**: test points, measurements, photos, bench notes, known-good baselines.

## Starter Workflow

1. Verify power rails and continuity before powering unknown boards.
2. Use current-limited bench supply for bring-up.
3. Probe critical signals (reset, clock, power, data lines) and record baselines.
4. Capture photos/measurements alongside repair or firmware changes.

## Related

- [[06 Reference/electronics-hardware-dev/electronics-hardware-dev-index|Electronics & Hardware Development - Index]]
- [[10 Hobbies/Soldering|Soldering]]
- [[06 Reference/electronics-hardware-dev/PCB Rework and Reverse Engineering|PCB Rework and Reverse Engineering]]
