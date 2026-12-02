# Evidence map

| Interview topic | Evidence to build here |
|---|---|
| Low-level C and assembly | Pi 3B boot code, STM32 startup/context switch, dsPIC routines |
| PAL/HAL design | `firmware/pal` plus two target backends and one unchanged demo application |
| ARINC 429 | logical codec, bit-order tests, ESP32 logic-level emulator, honest electrical limitation note |
| RS-422/RS-232 drivers | ring buffer, framing/error-handling design, PIC32/dsPIC/Pi peer tests |
| Ethernet driver | PIC32 MAC/PHY descriptor rings, counters and packet captures |
| Determinism | WCET-style measurements, jitter plots, partitioning demo |
| DO-178C method | HLR/LLR set, trace checker output, coverage analysis, review records |
| Safe AI use | deterministic gates, logged model outputs, measured failure rates and human review gate |
