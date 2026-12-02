# Avionics Platform Software Lab

Advanced-embedded track for the Honeywell Aerospace Software CoE skill target. It
extends this workspace's existing Mini-NIC/firmware labs toward boot software,
BSP/PAL design, avionics serial I/O, deterministic execution, DO-178C-style
evidence, and guarded AI-assisted development.

This is a **training and portfolio artefact**, not certification evidence for a
real programme. The documents make that boundary explicit instead of overstating
what home hardware can prove.

## Source plans

- [Advanced Embedded Engineer requirements](../../../honeywell-advanced-embedded-engineer-requirements.md)
- [Avionics home-lab plan](../../../honeywell-avionics-home-lab-plan.md)
- [Hardware inventory and existing firmware lab plan](../../../firmware-skills-home-lab-plan.md)

## Scope

| Area | Target |
|---|---|
| MCU firmware | PIC32MX795, dsPIC30F6014, ESP32, STM32H563/H755, optional RP2040 |
| Bare-metal architecture | Pi 3B AArch64, Cortex-M startup/context switch, MIPS PIC32 notes, QEMU PPC/x86 |
| SoC/Linux | Pi 5, BPI-M5 boot chain, device trees, kernel driver concepts, QEMU |
| Protocols/drivers | ARINC 429 logical codec, RS-422/RS-232 driver design, Ethernet MAC/PHY |
| Process | HLR/LLR requirements, traceability, requirements-based tests, review records |
| AI engineering | deterministic gates around model output, evaluation and audit logs |

## Layout

| Path | Contents |
|---|---|
| `firmware/pal/` | Portable PAL boundary headers. Target backends live in the MCU repositories |
| `firmware/protocols/arinc429/` | Portable ARINC 429 logical word codec seed |
| `firmware/lib/ring_buffer/` | Bounded byte FIFO used by serial-driver exercises |
| `process/` | DO-178C-style plans, requirements, traceability, review and coverage artefacts |
| `tools/` | Deterministic verification helpers, currently the traceability checker |
| `tests/host/` | Host-run C tests for portable logic |
| `targets/` | Board-specific lab assignments and implementation notes |
| `soc-linux/` | SoC Linux, boot-chain, QEMU and kernel-driver tracks |
| `docs/` | Hardware map, evidence map, AI-gate design, protocol notes |

## Quick verification

From this directory:

```sh
make test
```

This runs three independent layers: generic GCC host unit tests, Ceedling/Unity
unit tests, and Python peripheral/hardware-mock tests. The GCC layer also runs
`trace_check.py` to verify requirement-to-code/test links. Run a single shared
layer with `make test-gcc`, `make test-ceedling`, or `make test-python`. Run the
Pi 3B, Pi 5, and BPI-M5 suites with `make test-targets`, or run `make test` in an
individual `targets/<board>/` directory.

## Implementation order

1. Keep the host-testable protocol/PAL cores here and passing `make test`.
2. Implement thin target bindings in the MCU repos listed under `targets/`.
3. Add the RS-422/RS-232 driver exercise after the ring buffer is stable.
4. Build the ESP32 logic-level ARINC 429 emulator only after the logical codec
   and its bit-order tests are reviewed.
5. Use the Pi 3B/BPI-M5/QEMU tracks for boot and BSP evidence.
6. Expand the process package only around real implemented code; do not create
   paperwork disconnected from working artefacts.

## Safety boundary

Real ARINC 429 uses differential bipolar signalling around ±10 V. Never connect
that signalling directly to MCU or Pi GPIO. The initial work here is a logical
protocol codec and logic-level emulation exercise only; real electrical work
requires a proper ARINC 429 line driver/receiver or evaluation interface.
