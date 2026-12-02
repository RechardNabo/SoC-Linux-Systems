# PIC32MX795 Ethernet/USB Starter

**Role in advanced-embedded track:** PAL reference backend, RS-422/RS-232 driver, Ethernet MAC/PHY descriptor rings, signed bootloader study

**Implementation home:** `PIC32MX795-Ethernet-USB-Stater`

## Initial target tasks

- [ ] Implement a thin PAL UART backend against the existing UART driver.
- [ ] Use the central ring buffer in an RS-422 full-duplex echo/test application.
- [ ] Bring the existing Ethernet MAC/PHY notes into a descriptor-ring driver experiment.
- [ ] Document KSEG0/KSEG1 and DMA cache-coherency decisions.

## Evidence expected

- build/run instructions;
- test output or measurement data;
- limitations and hardware assumptions;
- links back to the central requirements/traceability artefacts.
