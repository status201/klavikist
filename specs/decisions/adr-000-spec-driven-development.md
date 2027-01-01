# ADR-000: The spec leads, the code follows

```yaml
id: adr-000-spec-driven-development
status: accepted
date: 2027-01-01
related:
  - ../README
```

## Context

The synth grows over a long time, in separate sessions, with help from AI agents that don't
remember the previous one. Knowledge that only lives in a conversation gets lost, and code
shows what happens but not what was meant.

## Decision

Behaviour is described in `specs/` before it is built. A guard and a lint enforce the
procedure in [`specs/README.md`](../README.md).

## Alternatives considered

- **Comments and a README**: rejected because they describe code after the fact and don't
  show what was decided on purpose.
- **Specs without enforcement**: rejected because they fall behind as soon as it gets busy.

## Consequences

- **Good:** every session starts from the same, current description.
- **Trade-off:** a small change takes an extra step. Refactors can skip it explicitly.
