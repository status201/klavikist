# ADR-005: Build with PlatformIO

```yaml
id: adr-005-platformio
status: accepted
date: 2027-01-01
related:
  - adr-001-hardware-independent-core
```

## Context

The firmware has several folders, one external library, and tests that run on a computer.
Building has to give the same result on every machine and in CI.

## Decision

`firmware/platformio.ini` describes the build, with pinned versions. One command builds,
uploads or tests.

## Alternatives considered

- **Arduino IDE**: rejected because libraries are installed by hand, and it has no tests.
- **Own makefiles**: rejected because they would repeat what PlatformIO already does.

## Consequences

- **Good:** libraries and versions are part of the repository.
- **Trade-off:** contributors need to install PlatformIO.
