# Wiring

*Audience: builders. You need to be able to solder, but not to understand electronics.*

This covers the prototype: keyboard, sound and display. Which pin does what in the final
synth is in [the pin map](../specs/architecture.md#pin-map).

## Before you start

- **Unplug the power before you move a wire.**
- Only use **3V** for these boards. A wire on **5V** can break the Teensy.
- Go by the labels printed on the boards, not by the colours of the wires.

## Parts

- Teensy 4.1 with an Audio Shield (revision D) on top
- MIDI FeatherWing
- Port expander MCP23017 with two STEMMA QT sockets
- OLED display, 2.42 inch, SSD1309, set to I2C
- Two cables with a STEMMA QT plug on one side and loose sockets on the other

The port expander only passes the signal on to the display for now. It needs no soldering.

## Connections

![Wiring of the MIDI board and the display](images/wiring-midi-and-display.png)

| From | To | Colour |
|---|---|---|
| MIDI FeatherWing GND | Audio Shield GND, next to pin 0 | black |
| MIDI FeatherWing RX | Audio Shield 0 | yellow |
| MIDI FeatherWing 3V | Audio Shield 3V | red |
| Expander, first cable | Audio Shield G, 3V, 18, 19 | black, red, blue, yellow |
| Expander, second cable | Display GND, VCC, SDA, SCL | black, red, blue, yellow |

- The MIDI board and the display share one 3V pin: solder their red wires to one short wire
  with a socket, and put shrink tube over the joint.
- The RES hole of the display stays empty.
- Keep the two I2C cables together under about 50 cm.

## Cables to the outside

- MIDI cable: from **MIDI OUT** of the KeyStep to **MIDI IN** of the FeatherWing.
- Headphones: in the Audio Shield. Start with a low volume.
- Power: the KeyStep and the Teensy each get 5 V over USB. Never connect the Teensy to a
  computer and a power bank at the same time.

Next: [put the firmware on the Teensy](getting-started.md).
