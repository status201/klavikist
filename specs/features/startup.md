# Startup

```yaml
id: startup
status: implemented
version: 1
related:
  - ../architecture
  - display
source:
  - firmware/src/main.cpp
  - firmware/src/app/StartupBeep.cpp
```

## Background

A synth without sound has many possible causes. The start sequence helps the builder to tell
them apart without measuring equipment.

## Requirements

- **REQ-codec-required**: Without an answer from the Audio Shield, the synth doesn't start.
  The LED blinks slowly and the serial monitor says what is wrong. It keeps trying.
- **REQ-beep-until-played**: A short beep sounds every three seconds until the first note
  arrives. Why: hearing the beep but no notes means that audio works and MIDI doesn't.
- **REQ-activity-led**: After starting, the LED is on while a key is down.
- **REQ-start-without-computer**: The synth starts by itself when no computer is connected,
  after waiting three seconds at most.

## Technical design

- Order: serial monitor → audio → display → MIDI.
- `StartupBeep` plays an ordinary note on channel 16 and never blocks the main loop.
- Sending `d` in the serial monitor opens or closes the event log, as Stop does.

## Scenarios

```gherkin
Scenario: The first note ends the beeping
  Given the synth is beeping
  When a key is pressed
  Then the beep doesn't return until the next start
# checked on hardware: specs/recipes/check-on-hardware.md

Scenario: The Audio Shield is not seated properly
  When the synth starts
  Then the LED blinks slowly and the serial monitor names the Audio Shield
# checked on hardware: specs/recipes/check-on-hardware.md
```
