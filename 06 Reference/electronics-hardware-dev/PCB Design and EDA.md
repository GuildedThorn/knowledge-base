---
summary: "Starter track for PCB design and EDA workflows, from schematic capture to fabrication outputs."
status: planned
tags: [reference, electronics, pcb, eda, hardware]
---

## Purpose

Document PCB design and EDA workflows for taking circuits from schematic to manufacturable board.

## Current State

- No personal PCB/EDA workflow documented in the vault.
- Related signal: Fritzing is installed on `nixos` and `scout` (see [[10 Hobbies/3D Printing and Fabrication|3D Printing and Fabrication]]), but Fritzing is not a full PCB production workflow.

## Key Topics

- **Schematic capture**: symbols, nets, ERC, hierarchical sheets, design reuse.
- **PCB layout**: footprints, stackup, placement, routing, DRC, copper pours, vias.
- **Manufacturing outputs**: Gerbers/drill files, BOM, CPL/pick-and-place, fab/assembly notes.
- **Libraries**: symbol/footprint management, verification, 3D models.
- **Design concerns**: power integrity, grounding, return paths, EMC basics, connector/mechanical constraints.

## Tools To Evaluate

- **KiCad** — open-source EDA; strong default candidate.
- **EasyEDA / JLC tools** — convenient for quick fab integration.
- **Altium/Cadence** — professional references; not currently documented as in use.

## Starter Workflow

1. Define board requirements (power, IO, size, connectors, environment).
2. Capture schematic and run ERC.
3. Assign/verify footprints and 3D models.
4. Lay out PCB, route, and run DRC.
5. Generate fabrication/assembly outputs and review before ordering.

## Related

- [[06 Reference/electronics-hardware-dev/electronics-hardware-dev-index|Electronics & Hardware Development - Index]]
- [[10 Hobbies/Soldering|Soldering]]
- [[10 Hobbies/3D Printing and Fabrication|3D Printing and Fabrication]]
