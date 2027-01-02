# Architecture

```yaml
id: architecture
status: implemented
version: 2
related:
  - decisions/adr-001-hardware-independent-core
  - decisions/adr-006-separate-power-supplies
source:
  - firmware/src/main.cpp
  - firmware/src/BoardConfig.h
```

## System

```mermaid
flowchart LR
  keys[KeyStep 37] -- MIDI --> midi[MIDI FeatherWing] -- Serial1 --> teensy[Teensy 4.1]
  teensy -- I2S --> shield[Audio Shield] --> phones[Headphones]
  teensy -- I2C --> display[OLED display]
  shield -. planned .-> amp[Amplifier and speakers]
  panel[Panel: pots, encoders, switches] -. planned .-> teensy
```

The dashed parts are designed and have pins reserved, but the firmware doesn't use them yet.

## Firmware layers

| Layer | Folder | Responsibility | May use |
|---|---|---|---|
| Core | `firmware/lib/klavikist_core` | Decisions and calculations, no hardware | Standard C++ only |
| Audio | `firmware/src/audio` | Turns voices, parameters and effects into sound | Core, Audio library |
| MIDI | `firmware/src/midi` | Decodes messages for one `MidiListener` | MIDI library |
| Display | `firmware/src/display` | Draws screens and sends them to the display | Core, U8g2 |
| App | `firmware/src/app` | Gives messages and time their meaning | All of the above |
| Composition | `firmware/src/main.cpp` | Creates the parts and connects them | All of the above |

- Audio, MIDI and Display don't know each other. `SynthController` connects them.
- Parts receive what they need through their constructor. Only `main.cpp` creates them.
- `ParameterSet` is the one place that holds the sound. The engine and screens read it.
- Nothing allocates memory while playing.

## Main loop

Every pass handles at most one MIDI message and sends at most one display row, so a note
waits a few milliseconds at most ([ADR-002](decisions/adr-002-display-in-rows.md)). Audio
runs on interrupts and doesn't depend on the loop. Nothing in the loop may block.

## Pin map

| Teensy pin | Use | State |
|---|---|---|
| 0 | MIDI in (RX1) | in use |
| 7, 8, 20, 21, 23 | Audio Shield (I2S) | in use |
| 13 | Status LED, shared with the SD socket on the Audio Shield | in use |
| 18, 19 | Main I2C bus: SDA, SCL | in use |
| 10, 11, 12 | SD socket on the Audio Shield | keep free |
| 15 | Volume pot | planned |
| 28, 29, 30, 31 | Multiplexer address S0 to S3, shared by both | planned |
| 41 | Multiplexer 1 signal: pots 1 to 16 on C0 to C15 | planned |
| 40 | Multiplexer 2 signal: pots 17 to 26 on C0 to C9; C10 to C15 to ground | planned |
| 32 | Interrupt of the port expanders | planned |
| 34 | Interrupt of the encoder boards | planned |
| 2, 3, 4, 33 | Effects loop with a second DAC | reserved |
| 24, 25 | Second I2C bus: SCL2, SDA2 | reserved |

An SD card goes into the socket of the Teensy itself, which uses none of these pins.

## I2C addresses

| Address | Device | State |
|---|---|---|
| 0x0A | Audio Shield codec (SGTL5000) | in use |
| 0x3C | OLED display (SSD1309) | in use |
| 0x20 to 0x23 | MCP23017 port expanders; 0x20 already carries the bus to the display | planned |
| 0x36, 0x37 | Single encoder boards | planned |
| 0x49 | Board with four encoders | planned |

All devices run on 3.3 V. Never connect 5 V to this bus.

## Power

The KeyStep and the Teensy share one 5 V source; the amplifier has its own
([ADR-006](decisions/adr-006-separate-power-supplies.md)). Never power the Teensy from a
computer and another source at the same time.

The amplifier gets 20 V in this order: power bank, PD trigger, 4 A fuse, switch, capacitor
(1000 µF), connector J6. Only the plus goes through the fuse and the switch. How to build and
check it is in [the wiring guide](../docs/wiring.md#power-for-the-amplifier).
