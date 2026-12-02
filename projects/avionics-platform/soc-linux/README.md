# SoC Linux track

This track carries the advanced-embedded Linux/SoC work that does not belong on
bare-metal MCUs. It complements, rather than replaces, the existing Mini-NIC lab.

| Subtrack | Focus |
|---|---|
| `boot-chain/` | BPI-M5 TF-A/U-Boot/device tree/rootfs and reset-to-Linux documentation |
| `qemu/` | PPC and x86 architecture exposure without buying boards first |
| `drivers/` | Linux kernel driver concepts tied back to MCU register devices |

The Pi 5 is the host/evidence runner. The BPI-M5 is the boot-chain and network
peer target. QEMU covers PPC/x86 practice where home hardware is not available.
