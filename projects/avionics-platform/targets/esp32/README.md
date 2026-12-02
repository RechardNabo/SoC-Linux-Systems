# ESP32

**Role in advanced-embedded track:** logic-level ARINC 429 emulator and dual-core interference measurements

**Implementation home:** `ESP32-Industrial-Project`

## Initial target tasks

- [ ] Generate logic-level 429 bit sequences with the RMT peripheral.
- [ ] Decode the same stream and compare it with the central codec test vectors.
- [ ] Add controlled parity/timing error injection.
- [ ] Measure jitter when the second core is loaded.
- [ ] Keep the output clearly labelled as logic-level emulation, not electrical ARINC 429.

## Evidence expected

- build/run instructions;
- test output or measurement data;
- limitations and hardware assumptions;
- links back to the central requirements/traceability artefacts.
