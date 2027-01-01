# ADR-002: Send the display one row at a time

```yaml
id: adr-002-display-in-rows
status: accepted
date: 2027-01-01
related:
  - ../features/display
```

## Context

Sending a full frame over I2C takes about 25 ms. The main loop can't read MIDI during that
time, and a player feels such a delay.

## Decision

`OledDisplay` sends one of the eight rows per pass of the main loop, which takes about 3 ms.
A new frame starts when the previous one is complete.

## Alternatives considered

- **Full frames at a lower rate**: rejected because notes would still be late now and then,
  which is worse than always being a little late.
- **Sending in the background (DMA)**: rejected because U8g2 doesn't support it, and the
  result would hardly be better.
- **A display on SPI**: rejected because it needs more wires to the lid and more pins.

## Consequences

- **Good:** the delay of a note stays below what a player can feel.
- **Trade-off:** a frame can briefly show the old and new image together. At 20 frames per
  second this isn't visible in practice.
