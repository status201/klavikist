# Getting started with the firmware

*Audience: builders and contributors who can use a terminal.*

## You need

- [PlatformIO](https://platformio.org/install), as an editor extension or on the command line
- A USB cable that carries data, not a charging cable
- The electronics, connected as in [wiring.md](wiring.md)
- Node.js 22 or newer and a C++ compiler, only if you want to change something

On Linux, the Teensy also needs [udev rules](https://www.pjrc.com/teensy/00-teensy.rules).

## Upload

Disconnect the power bank from the Teensy first. Then, in the `firmware` folder:

```bash
pio run --target upload
```

If the upload doesn't start, press the button on the Teensy once. The synth starts by itself.

## Watch what happens

```bash
pio device monitor
```

Every note and knob appears as a line of text. Type `d` to open or close the MIDI log on the
display.

## Test

```bash
npm test              # logic of the synth, runs on your computer
npm run spec:lint     # specs and documents
```

What tests can't judge is in [the hardware checklist](../specs/recipes/check-on-hardware.md).
