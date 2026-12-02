# Raspberry Pi 3B SoC/Bare-Metal Target Tests

This target has its own Ceedling/Unity tests, standalone GCC tests, and Python
hardware mocks for AArch64 image/stack memory layout validation before boot-stage integration.

Run all layers from this directory with `make test`. Individual commands are
`make test-ceedling`, `make test-gcc`, and `make test-python`. These checks cover
portable contracts only; boot logs, real kernel/firmware interaction and target
hardware remain separate integration/HIL evidence.
