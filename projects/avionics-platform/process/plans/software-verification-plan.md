# Software Verification Plan — Avionics Platform Software Lab

## Verification methods

| Method | Current use |
|---|---|
| Requirements-based host tests | Portable codec and ring-buffer behaviour |
| Traceability analysis | `tools/trace_check.py` as a deterministic gate |
| Review | Checklist-based review before target integration |
| Structural coverage | Host-side measurement once the module stabilises |
| Target tests | Later HIL tests in the board-specific repositories |

## Independence

For this home lab the author and verifier may be the same person. That is a
known deviation from real certification practice. Mitigation: tests and trace
checks are deterministic, documented, and rerun after changes.

## Acceptance gate

A portable module is accepted only when:

- every requirement has a design reference, code reference and test reference;
- every test marker is traced to a requirement;
- host tests pass;
- review findings are closed or recorded with justification;
- limitations are stated in the module documentation.

## Coverage note

Host coverage is useful evidence for logic quality, but it is not target-level
structural coverage. If MC/DC is measured later, the report must state compiler,
flags, source revision, excluded code and analysis of uncovered conditions.
