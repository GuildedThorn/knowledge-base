---
summary: "Starter track for circuit simulation using SPICE tools to validate designs before building."
status: planned
tags: [reference, electronics, simulation, spice, hardware]
---

## Purpose

Document circuit simulation workflows for validating analog/digital/mixed designs before prototyping.

## Current State

- No circuit simulation/SPICE field documented in the vault.

## Key Topics

- **Tools**: ngspice, LTspice, KiCad SPICE integration, Qucs-S/Xyce (as applicable).
- **Models**: component models, subcircuits, vendor SPICE models, model validation.
- **Analyses**: DC operating point, transient, AC/frequency response, parameter sweeps, Monte Carlo basics.
- **Workflow**: simulate before layout, compare against bench measurements, document assumptions.

## Starter Workflow

1. Define the circuit question (startup, ripple, filter response, switching behavior).
2. Build a minimal schematic with trusted models.
3. Run the appropriate analysis and record expected ranges.
4. Compare simulation to bench measurements and refine models.

## Related

- [[06 Reference/electronics-hardware-dev/electronics-hardware-dev-index|Electronics & Hardware Development - Index]]
- [[06 Reference/electronics-hardware-dev/PCB Design and EDA|PCB Design and EDA]]
- [[06 Reference/electronics-hardware-dev/Power Electronics and Energy Systems|Power Electronics and Energy Systems]]
