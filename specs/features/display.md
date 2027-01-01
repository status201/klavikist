# Display

```yaml
id: display
status: implemented
version: 1
related:
  - ../decisions/adr-002-display-in-rows
  - ../decisions/adr-004-one-encoder-per-column
  - sound-parameters
source:
  - firmware/lib/klavikist_core/src/ScreenSelector.cpp
  - firmware/lib/klavikist_core/src/EventLog.cpp
  - firmware/src/display/UserInterface.cpp
  - firmware/src/display/HomeScreen.cpp
  - firmware/src/display/ParameterScreen.cpp
  - firmware/src/display/EventLogScreen.cpp
  - firmware/src/display/OledDisplay.cpp
```

## Background

The display shows what the synth is doing and what a knob changes. It has 128 × 64 pixels,
so each screen has one purpose.

![The screens](../../docs/images/screens.png)

## Requirements

- **REQ-home-screen**: The home screen shows the waveform, tempo, held notes, eight voices,
  mod strip and aftertouch.
- **REQ-notes-in-playing-order**: Held notes are shown in the order in which they were played.
- **REQ-parameter-screen**: Turning a knob shows its bank: four columns, one per knob, with
  the turned parameter large and highlighted. Two seconds after the last change, the
  previous screen returns.
- **REQ-envelope-shape**: The envelope bank also draws the shape of the envelope.
- **REQ-event-log-screen**: The event log shows the six most recent events, oldest on top.
  It stays visible while knobs turn. Why: it is there to see what the knobs send.
- **REQ-playing-goes-first**: Updating the display never makes a note wait noticeably.
- **REQ-display-optional**: Without a display the synth plays as usual.

## Technical design

- `ScreenSelector` decides which screen is visible; it doesn't draw.
- Each screen implements `Screen::draw()` and only reads state.
- `UserInterface` draws a frame at most every 50 ms. `OledDisplay` sends it row by row.

## Scenarios

```gherkin
Scenario: The parameter screen disappears by itself
  Given the home screen
  When a knob is turned and then left alone for two seconds
  Then the parameter screen appears, and the home screen returns
# pinned by: firmware/test/test_screen_selector/test_screen_selector.cpp

Scenario: The event log stays open
  Given the event log is open
  When a knob is turned
  Then the event log remains visible
# pinned by: firmware/test/test_screen_selector/test_screen_selector.cpp

Scenario: The log drops its oldest line
  Given a full event log
  When a new event arrives
  Then the oldest line disappears
# pinned by: firmware/test/test_event_log/test_event_log.cpp

Scenario: Held notes follow the playing order
  When D#3, C3 and G3 are played in that order
  Then they are listed in that order
# pinned by: firmware/test/test_voice_allocator/test_voice_allocator.cpp
```

## Open questions

- The pages behind the four encoders, and how the fifth one steps through them
  ([ADR-004](../decisions/adr-004-one-encoder-per-column.md)).
