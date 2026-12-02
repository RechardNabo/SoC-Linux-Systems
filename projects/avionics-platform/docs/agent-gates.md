# AI-agent gates

AI output in this lab is treated as untrusted draft material. Every generated
artefact must pass deterministic checks before human review.

## Pipeline

```text
requirements draft -> ID/wording/duplicate checker -> human review
code draft         -> compiler + static checks + tests -> human review
test draft         -> test execution + trace checker   -> human review
documentation      -> link/reference checks            -> human review
```

## Required audit data

For each agent-assisted change record:

- prompt or task statement;
- model/tool version where available;
- generated artefact hash or diff;
- deterministic gate result;
- human accept/reject/edit decision;
- defect found later, if any.

## Aerospace-specific boundary

AI output is not verification evidence. Deterministic tool output can support
verification, but tool qualification and independence rules in a real programme
are outside the scope of this home-lab exercise. The correct home-lab posture is:
measure failure rates, keep gates independent, and preserve human accountability.
