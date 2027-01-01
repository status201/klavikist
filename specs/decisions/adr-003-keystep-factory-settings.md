# ADR-003: Use the factory settings of the KeyStep

```yaml
id: adr-003-keystep-factory-settings
status: accepted
date: 2027-01-01
related:
  - ../features/sound-parameters
  - ../features/midi-input
```

## Context

The KeyStep 37 has four knobs and four banks, so it can send 16 control numbers. Those can
be changed with the software of the manufacturer.

## Decision

The parameter table uses the control numbers that the KeyStep sends from the factory. The
keyboard needs no setup.

## Alternatives considered

- **Own numbers, programmed into the keyboard**: rejected because a reset or another keyboard
  would silently break the knobs.
- **Learning the numbers in the synth**: rejected for now because it needs a menu and storage.

## Consequences

- **Good:** works straight out of the box, and filter and envelope use customary MIDI numbers.
- **Trade-off:** the numbers look arbitrary, and another keyboard may need a change in the table.
