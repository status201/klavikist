# Recipe: check on hardware

```yaml
id: check-on-hardware
status: implemented
version: 1
related:
  - ../features/startup
  - ../features/voice-engine
  - ../features/effects
  - ../features/midi-input
```

Use this after uploading a change that automated tests can't judge. Start with the volume low.

## Steps

1. **Start.** Switch on without a computer. The beep comes within a few seconds, and the
   display shows the home screen.
2. **Keys.** Play one note: the beeping ends and the LED follows the key. Hold eight notes,
   then a ninth: the first one stops.
3. **Strips.** Hold a chord and move the pitch strip and mod strip. Press harder for
   aftertouch. Everything follows without clicks.
4. **Knobs.** Turn all four knobs in all four banks. Each one shows its own name and value,
   and changes the sound.
5. **Effects.** Delay mix and feedback at their maximum: the echoes die out.
6. **Event log.** Press Stop on the keyboard. Each control you use adds a line. Press Stop
   again to return.
7. **Clock.** Start the sequencer. The home screen shows its tempo.
8. **Display and notes together.** Play fast while turning a knob. No note comes late.

After a change to the start sequence, also remove the Audio Shield with the power off, and
start: the LED blinks slowly.
