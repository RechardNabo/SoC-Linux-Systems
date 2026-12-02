# Raspberry Pi 3B

**Role in advanced-embedded track:** bare-metal AArch64 boot/BSP practice

**Implementation home:** `devices/rpi3b or a future bare-metal repo`

## Initial target tasks

- [ ] Produce UART output from a bare-metal image.
- [ ] Drop from EL2 to EL1, install vector table and configure timer interrupt.
- [ ] Enable MMU/caches and measure the effect on memory-copy performance.
- [ ] Document reset-to-program execution as a boot-flow diagram.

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
