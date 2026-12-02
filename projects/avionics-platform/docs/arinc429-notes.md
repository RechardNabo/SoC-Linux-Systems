# ARINC 429 implementation notes

Public summaries consistently describe the 32-bit word as:

```text
bit 32      parity
bits 31-30  SSM
bits 29-11  data
bits 10-9   SDI
bits 8-1    label
```

They also warn that label bit significance/transmission order is a common
implementation error. This project therefore separates:

1. a canonical host-word representation used by `a429_pack`/`a429_unpack`; and
2. an explicit wire-sequence helper used when generating or validating a serial
   bit stream.

Before connecting any emulator or driver to real equipment, validate the bit
ordering against the controlled ARINC 429 specification and the interface
hardware documentation. Vendor summaries are useful for learning but are not a
substitute for the controlled specification in a real programme.

Reference starting points used for the initial note:

- MAX Technologies ARINC 429 summary: https://www.maxt.com/mxf/arinc_429_spec.html
- ETEP ARINC 429 decoder notes: https://www.etep.com/tools/arinc-429-decoder

Electrical warning: real ARINC 429 signalling is differential bipolar around
±10 V. Do not connect it to MCU or Pi GPIO. Use proper line-driver/receiver or
interface hardware.
