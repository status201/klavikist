# Effects

```yaml
id: effects
status: implemented
version: 1
related:
  - voice-engine
  - sound-parameters
source:
  - firmware/src/audio/EffectsSection.cpp
```

## Background

A delay and a reverb give the dry voices space. They run on the Teensy, so the synth needs
no external effects.

## Requirements

- **REQ-parallel-effects**: Delay and reverb both receive the dry signal and are mixed next
  to it. Why: the dry sound stays equally loud and clear, whatever the effects do.
- **REQ-stable-feedback**: Delay feedback always stays below 100 %, so echoes die out.
- **REQ-effects-off**: With both mixes at zero, only the dry signal is heard.

## Technical design

- `EffectsSection` takes one source and offers one output. It has one setter per parameter.
- The delay needs audio memory for its longest time. Raising the maximum delay time means
  raising `AUDIO_MEMORY_BLOCKS` in `main.cpp` as well.

## Scenarios

```gherkin
Scenario: Echoes die out
  Given delay mix and delay feedback at their maximum
  When one short note is played
  Then the echoes become softer until it is silent
# checked on hardware: specs/recipes/check-on-hardware.md
```
