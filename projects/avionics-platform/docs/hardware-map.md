# Hardware map

| Board | Use in this lab | Existing implementation home |
|---|---|---|
| PIC32MX795 Ethernet/USB Starter | PAL reference backend, RS-422/232 driver, Ethernet MAC/PHY, bootloader study | `PIC32MX795-Ethernet-USB-Stater` |
| dsPIC30F6014 | Assembly routines, RS-422 bus peer, Linux register-device peer | `dsPIC30F6014-High-Performance-16-Bit-Digital_Signal_Controllers` |
| ESP32 | Logic-level ARINC 429 emulator using RMT, dual-core interference measurements | `ESP32-Industrial-Project` |
| STM32H563 | Cortex-M33 startup, PendSV context switch, MPU/time-partition demo | `NUCLEO-H563ZI-Firmware-Projects` |
| STM32H755 | Dual-core mailbox, shared-resource interference and partitioning experiments | `NUCLEO-H755ZI-Q-Firmware-Projects` |
| RP2040 Pico | Optional low-cost dual-core Cortex-M0+ experiments | `Raspberry-Pi-Pico-Dual-Core-Arm_Cortex-M0` |
| Raspberry Pi 3B | Bare-metal AArch64 boot, MMU/cache/vector-table practice | `devices/rpi3b` / future target repo |
| Pi 5 | Host test runner, Linux driver host, CI evidence runner | `devices/rpi5` |
| BPI-M5 | TF-A/U-Boot/device-tree boot-chain lab and Ethernet peer | `devices/bpi-m5` |
| PC/WSL2/QEMU | PPC and x86 boot exercises, portable host tests | local workstation |

Do not duplicate portable logic across the board repos. Keep it here until a
stable shared-library boundary exists, then use a deliberate import mechanism.
