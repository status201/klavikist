# Wiring

*Audience: builders. You need to be able to solder, but not to understand electronics.*

This covers the prototype: keyboard, sound, display and the power for the amplifier. Which pin does what in the final
synth is in [the pin map](../specs/architecture.md#pin-map).

## Before you start

- **Unplug the power before you move a wire.**
- Only use **3V** for the boards around the Teensy. A wire on **5V** can break it.
- The amplifier runs on **20 V**. Keep those wires away from all other boards.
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

To hear the prototype, [put the firmware on the Teensy](getting-started.md). The amplifier is a
separate job, and headphones work without it.

## Power for the amplifier

![From the power bank to the amplifier](images/wiring-amplifier-power.png)

You need: a power bank with USB Power Delivery (20 V), a PD trigger, a 4 A fuse with holder, a
switch with flat connectors, a capacitor of 1000 µF and 35 V, red and black wire of 1 mm², the
power plug of the KABD-430, a multimeter and a resistor of 1 kΩ.

![The capacitor, switch, plug and placement up close](images/wiring-amplifier-details.png)

### Solder

1. Set the trigger to 20 V and measure it (point A). Then disconnect the power bank, and take
   the fuse out of its holder.
2. Shorten the wires of the plug to 20 cm. Hold the plug in connector J6, the black one in the
   middle, and check that red ends at `VCC` and black at `GND`. Take it out again.
3. Red: trigger `+`, fuse holder, switch, capacitor. Black: trigger `−`, capacitor.
4. Join the wires of the plug to the capacitor: black to the leg at the **stripe**, red to the
   other leg. **The wrong way round, a capacitor can burst.**

Do not tin wires that go into a screw terminal or a crimp connector: they come loose over time.

### Check, with the plug out of the amplifier

Put the fuse in, and keep the power bank disconnected.

| Between | Switch | Multimeter beeps |
|---|---|---|
| Trigger `+` and red in the plug | on | yes |
| Trigger `+` and red in the plug | off | no |
| Trigger `−` and black in the plug | either | yes |
| Red and black in the plug | on, and off | no, except one short beep |

Then connect the power bank and switch on. The plug (point B) must give **+20 V, without a minus
sign**. Switch off, disconnect the power bank, and hold the resistor between red and black for ten
seconds. The capacitor is empty when the multimeter shows less than 1 V. Without the resistor,
that can take hours.

### First start

1. Put the amplifier on wood or cardboard, not on its silver bag: that can conduct.
2. Leave the speakers and the programmer disconnected.
3. Push the plug into J6, connect the power bank, and switch on.

Two green LEDs light up, and a Bluetooth device called `DAKAB` appears. Switch off at once if
anything smells or gets hot.

**Don't connect the speakers yet.** Without the right filter in the amplifier, low notes can
break the tweeters.

### The programmer

- It belongs in connector **J4**, which has `SCL` and `SDA` printed on the back of the board. J9
  next to it looks the same, but is for digital audio.
- Only connect it while programming. The manufacturer says to remove it afterwards.
