---
summary: "Starter track for FPGA development, HDL, simulation, and digital logic workflows."
status: planned
tags: [reference, electronics, fpga, hdl, digital-logic]
---

## Purpose

Document FPGA and digital logic development from HDL basics to synthesis, simulation, and board bring-up.

## Current State

- No FPGA/HDL notes documented in the vault.

## Key Topics

- **HDL**: Verilog/SystemVerilog, VHDL, combinational/sequential logic, FSMs.
- **Tooling**: Yosys, nextpnr, icestorm/Project Trellis/Apicula (open flows), vendor tools (Vivado/Quartus) where needed.
- **Simulation**: Verilator, Icarus Verilog, GHDL, cocotb, testbenches, waveform inspection.
- **Boards**: iCE40, ECP5, Tang Nano/Gowin, Artix-class dev boards; constraints and pin mapping.
- **Practices**: clock domains, reset strategy, timing constraints, resource utilization, on-board debug.

## Starter Workflow

1. Learn digital logic primitives and write a small HDL module.
2. Simulate with a testbench before synthesis.
3. Synthesize/place/route for a specific board.
4. Verify pin constraints and flash bitstream.
5. Debug with LEDs, UART, or logic analyzer/ILA.

## Related

- [[06 Reference/electronics-hardware-dev/electronics-hardware-dev-index|Electronics & Hardware Development - Index]]
- [[06 Reference/electronics-hardware-dev/Electronics Lab and Test Measurement|Electronics Lab and Test Measurement]]
- [[06 Reference/programming-languages/c99/c99-index|C99 - Learning Guide]]
