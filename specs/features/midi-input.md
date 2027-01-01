# MIDI input

```yaml
id: midi-input
status: implemented
version: 1
related:
  - sound-parameters
  - voice-engine
  - display
source:
  - firmware/src/midi/MidiInput.cpp
  - firmware/src/app/SynthController.cpp
  - firmware/src/app/EventReporter.cpp
  - firmware/lib/klavikist_core/src/TempoTracker.cpp
```

## Background

The keyboard is the only way to play the synth, and for now also the only way to change the
sound. This spec says what every message does.

## Requirements

- **REQ-all-channels**: The synth listens to all 16 channels.
- **REQ-message-meaning**: Messages have this effect:

  | Message | Effect |
  |---|---|
  | Note on, note off | Starts or stops a voice |
  | Control change of a parameter | Changes that [parameter](sound-parameters.md) |
  | Control change 1 (mod strip) | Brightness |
  | Control change 11 | Expression: overall level |
  | Control change 64 | Sustain pedal |
  | Control change 120, 123 | Stops all notes |
  | Pitch bend | Up to two semitones up or down |
  | Aftertouch, channel or per key | Brightness of all voices |
  | Program change, start, continue | Reported only |
  | Stop | Opens or closes the event log |
  | Clock | Tempo on the home screen |

- **REQ-report-events**: Each message in the table is reported as one line of text, to the
  event log and the serial monitor alike. Exceptions are note off and clock.
  Why: they would push everything else out of view.
- **REQ-unknown-controls-visible**: An unknown control change is reported as "not mapped"
  and changes nothing.
- **REQ-tempo-timeout**: The tempo disappears one second after the last clock message.

## Technical design

- `MidiInput` hides the MIDI library and passes messages to one `MidiListener`.
- `SynthController` is that listener. It is the only place that gives messages a meaning.
- `EventReporter` formats the lines. The event log cuts them to the display width.
- `TempoTracker` averages the time between clock ticks, 24 per beat.

## Scenarios

```gherkin
Scenario: A steady clock gives a tempo
  Given 24 clock messages per beat at 120 beats per minute
  Then the tempo reads 120
# pinned by: firmware/test/test_tempo_tracker/test_tempo_tracker.cpp

Scenario: The clock stops and starts again
  Given the clock has been silent for five seconds
  When it starts again
  Then the pause doesn't influence the new tempo
# pinned by: firmware/test/test_tempo_tracker/test_tempo_tracker.cpp

Scenario: Every control on the keyboard arrives
  When each key, strip, knob and transport button is used
  Then the event log shows a line for it
# checked on hardware: specs/recipes/check-on-hardware.md
```
