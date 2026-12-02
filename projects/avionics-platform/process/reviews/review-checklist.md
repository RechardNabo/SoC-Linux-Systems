# Review Checklist

## Requirements

- [ ] Each requirement is necessary, unambiguous and testable.
- [ ] Each LLR traces to exactly one parent HLR unless a broader relationship is justified.
- [ ] No requirement describes implementation when the need can be stated behaviourally.

## Design/code

- [ ] No dynamic allocation in target-facing logic.
- [ ] Loops and buffers are bounded.
- [ ] Error codes are explicit and tested.
- [ ] Logical protocol representation is not confused with physical wire order.
- [ ] Volatile/MMIO use is confined to target backends, not portable logic.

## Verification

- [ ] Each requirement has at least one test marker.
- [ ] Each test marker traces back to a requirement.
- [ ] Negative tests cover invalid input and corruption detection.
- [ ] Coverage gaps have written analysis, not just a percentage.

## Honesty boundary

- [ ] Emulation is labelled as emulation.
- [ ] Host evidence is not presented as target certification evidence.
- [ ] AI-generated output is not treated as independent verification evidence.
