# Software Development Plan — Avionics Platform Software Lab

## Scope

This plan governs the portable ARINC 429 logical codec, serial-driver support
utilities, PAL boundary definitions, and their host verification. It is a small
practice analogue of a DO-178C development plan, not a certification plan for a
real airborne product.

## Lifecycle

1. Write or update requirements before implementation.
2. Record design decisions in the relevant header, target note or design note.
3. Implement portable logic with fixed bounds and no dynamic allocation after init.
4. Add requirements-based host tests and trace markers.
5. Run `make test` before accepting a change.
6. Record defects and review outcomes instead of silently fixing evidence away.

## Coding rules

- C99 for portable firmware logic.
- No heap allocation in target-facing modules.
- Bounded loops and fixed-size storage.
- Validate pointers, ranges and state at module boundaries.
- Return explicit status codes; no hidden partial success.
- Keep electrical/physical-layer assumptions out of logical protocol code.

## Configuration management

Use small, reviewable commits. Baseline only passing states. Problem reports go
in `process/problem-reports/defect-log.md` when they affect requirements,
verification or target behaviour.
