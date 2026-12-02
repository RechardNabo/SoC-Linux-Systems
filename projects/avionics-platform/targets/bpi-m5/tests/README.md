# Banana Pi BPI-M5 Linux Boot Target Tests

This target has its own Ceedling/Unity tests, standalone GCC tests, and Python
hardware mocks for Boot image load-range and entry-point validation for the U-Boot/boot-chain exercise.

Run all layers from this directory with `make test`. Individual commands are
`make test-ceedling`, `make test-gcc`, and `make test-python`. These checks cover
portable contracts only; boot logs, real kernel/firmware interaction and target
hardware remain separate integration/HIL evidence.
