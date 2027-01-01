# ADR-006: Separate supplies for the logic and the amplifier

```yaml
id: adr-006-separate-power-supplies
status: accepted
date: 2027-01-01
related:
  - ../architecture
```

## Context

The synth must work without a wall socket. The KeyStep and Teensy need 5 V and little
current; the amplifier needs 20 V. Power from a computer made digital noise audible. Many
power banks switch off when little current flows.

## Decision

The KeyStep and Teensy share a 5 V power bank. They use its USB-C output, which stayed on
with this small load, and split it with a passive cable. The amplifier has its own power
bank with USB Power Delivery.

## Alternatives considered

- **One power bank with a converter**: rejected because noise of the amplifier could reach
  the audio through the shared supply.
- **A powered USB hub**: rejected because some hubs only give power when a computer is present.
- **Power from a computer**: rejected for playing because of the noise. It is fine for uploading.

## Consequences

- **Good:** quiet, portable, and each part can be tested separately.
- **Trade-off:** two batteries to charge, and another power bank may still switch off.
