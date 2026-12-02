# Raspberry Pi 5

**Role in advanced-embedded track:** host test runner, Linux driver host, CI/evidence runner

**Implementation home:** `devices/rpi5`

## Initial target tasks

- [ ] Run host and hardware-in-the-loop test automation.
- [ ] Use QEMU/VM images for driver exercises that cannot run in WSL2.
- [ ] Host the agent-gate evaluation harness and audit logs.
- [ ] Use USB/serial adapters as RS-422 test peers.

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
