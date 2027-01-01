# ADR-001: Decisions live in a core without hardware

```yaml
id: adr-001-hardware-independent-core
status: accepted
date: 2027-01-01
related:
  - ../architecture
```

## Context

Testing on the synth takes an upload, a keyboard and ears. Much of the code doesn't need any
of those: choosing voices, converting values, deciding which screen is visible.

## Decision

Logic that can do without hardware lives in `firmware/lib/klavikist_core`. It uses only the
C++ standard library, receives the time as an argument, and is tested on a computer.

## Alternatives considered

- **Everything in one sketch**: rejected because nothing could be tested apart.
- **Simulating the Arduino and audio libraries**: rejected because the simulation would be
  more work than the logic, and could be wrong itself.

## Consequences

- **Good:** tests run in seconds, also in CI.
- **Trade-off:** sound and drawing still need [a check by hand](../recipes/check-on-hardware.md).
