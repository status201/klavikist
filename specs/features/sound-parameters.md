# Sound parameters

```yaml
id: sound-parameters
status: implemented
version: 1
related:
  - ../decisions/adr-003-keystep-factory-settings
  - midi-input
  - display
source:
  - firmware/lib/klavikist_core/src/Parameter.h
  - firmware/lib/klavikist_core/src/Parameter.cpp
```

## Background

A sound is a set of 16 knob positions. The engine needs them as hertz, milliseconds and
levels; the player needs to read them. One table describes every parameter, so the knob,
the sound and the display can't disagree.

## Requirements

- **REQ-sixteen-parameters**: There are 16 parameters in four banks of four, in this order:

  | Bank | Knob 1 | Knob 2 | Knob 3 | Knob 4 |
  |---|---|---|---|---|
  | A Effects | Reverb mix | Delay mix | Delay time | Delay feedback |
  | B Filter | Cutoff | Resonance | Vibrato rate | Vibrato depth |
  | C Envelope | Attack | Decay | Sustain | Release |
  | D Sound | Waveform | Reverb size | Sub oscillator | Volume |

- **REQ-single-parameter-table**: Control number, names, default, range, curve and unit of
  a parameter are defined once, in the table in `Parameter.cpp`.
- **REQ-full-knob-range**: Position 0 gives the minimum and position 127 the maximum.
- **REQ-musical-curves**: Cutoff is exponential, and envelope times are finer at the low end.
  Why: that is where the ear notices small changes.
- **REQ-readable-values**: Values are shown in the unit a musician expects, such as
  `1.9 kHz`, `299 ms` or `triangle`.
- **REQ-default-sound**: The synth starts with a playable sound, without touching a knob.

## Technical design

- `ParameterSpec` is one row of the table. `specOf()` finds it by id, and
  `findByControlChange()` by MIDI control number.
- `ParameterSet` holds the positions. `value()` converts for the engine, `format()` for the
  player.
- Short names have at most five characters, the width of one column on the display.
- Positions aren't stored: after switching off, the default sound returns.

## Scenarios

```gherkin
Scenario: A knob covers the whole range
  Given any parameter
  When its knob goes from 0 to 127
  Then its value goes from the minimum to the maximum
# pinned by: firmware/test/test_parameter/test_parameter.cpp

Scenario: The waveform knob has four equal steps
  When the waveform knob is at 0, 32, 64 and 127
  Then the waveform is sawtooth, square, triangle and sine
# pinned by: firmware/test/test_parameter/test_parameter.cpp

Scenario: A control number without a parameter
  When a control change arrives that is not in the table
  Then no parameter changes
# pinned by: firmware/test/test_parameter/test_parameter.cpp
```

## Open questions

- Saving and loading sounds on an SD card, possibly selected by program change.
