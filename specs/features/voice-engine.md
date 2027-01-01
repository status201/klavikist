# Voice engine

```yaml
id: voice-engine
status: implemented
version: 1
related:
  - ../architecture
  - sound-parameters
source:
  - firmware/lib/klavikist_core/src/VoiceAllocator.cpp
  - firmware/lib/klavikist_core/src/Note.cpp
  - firmware/src/audio/SynthEngine.cpp
  - firmware/src/audio/SynthVoice.cpp
```

## Background

The synth is polyphonic: it plays up to eight notes at once. Something has to decide which
voice plays which note, and what happens to the ninth. That decision is separate from the
sound itself, so it can be tested without hardware.

## Requirements

- **REQ-eight-voices**: Up to eight notes sound at the same time.
- **REQ-voice-choice**: A new note goes to the voice that already plays the same note on the
  same channel, else to a free voice, else to the voice that started longest ago.
  Why: reusing the voice stops repeated notes from filling up all voices.
- **REQ-free-voice-rotation**: Among free voices, the one that started longest ago is used.
  Why: its release has had the most time to fade out.
- **REQ-sustain-pedal**: While the pedal is down, released notes keep sounding. When it goes
  up, only notes whose key is no longer down stop.
- **REQ-all-notes-off**: All notes can be stopped at once, whatever the pedal does.
- **REQ-velocity-level**: Harder playing is louder. The softest note remains audible.
- **REQ-pitch-sources**: Pitch bend and vibrato shift all voices together.
- **REQ-brightness-sources**: The mod strip and aftertouch open the filter further than the
  cutoff knob, never beyond the cutoff maximum.

## Technical design

- `VoiceAllocator` keeps the state of each voice. It returns the voice to start, or a
  `VoiceMask` of voices to stop. `SynthEngine` carries that out.
- `VoiceAllocator::heldVoices()` lists the held keys in the order they were played.
- Signal path of a `SynthVoice`: main and sub oscillator → mixer → low-pass filter →
  envelope. The sub oscillator is a square wave one octave lower.
- Voices are mixed in groups of four, pass one level stage (volume × expression) and go
  to the [effects](effects.md).
- Pitch is updated every 2 ms.

## Scenarios

```gherkin
Scenario: The ninth note takes the oldest voice
  Given eight notes are held
  When a ninth note starts
  Then it takes the voice that started first
# pinned by: firmware/test/test_voice_allocator/test_voice_allocator.cpp

Scenario: A free voice is never skipped
  Given eight notes are held and one is released
  When a new note starts
  Then it uses the released voice
# pinned by: firmware/test/test_voice_allocator/test_voice_allocator.cpp

Scenario: The pedal goes up while a key is still down
  Given the pedal is down, one note is held and one is released
  When the pedal goes up
  Then only the released note stops
# pinned by: firmware/test/test_voice_allocator/test_voice_allocator.cpp

Scenario: Vibrato, pitch bend and brightness
  Given a held chord
  When the strips, aftertouch or vibrato depth change
  Then the whole chord follows without clicks
# checked on hardware: specs/recipes/check-on-hardware.md
```
