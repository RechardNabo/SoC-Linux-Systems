# Banana Pi BPI-M5

**Role in advanced-embedded track:** TF-A/U-Boot/device-tree boot-chain lab and Ethernet peer

**Implementation home:** `devices/bpi-m5`

## Initial target tasks

- [ ] Build U-Boot and understand the ROM/TF-A stages before it.
- [ ] Modify a device tree and boot a minimal root filesystem.
- [ ] Document each boot stage and its evidence.
- [ ] Act as an Ethernet traffic peer for PIC32 driver tests.

## Evidence expected

- build/run instructions;
- test output or measurement data;
- limitations and hardware assumptions;
- links back to the central requirements/traceability artefacts.

## Target unit tests

This target has independent Ceedling/Unity, generic GCC, and Python hardware-mock
tests. Run all of them with `make test` from this directory; see
[`tests/README.md`](tests/README.md). These unit tests validate portable logic,
not actual board boot or kernel-driver integration.
