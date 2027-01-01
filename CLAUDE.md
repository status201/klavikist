# CLAUDE.md

*Audience: AI agents working in this repository.*

Klavikist is a DIY hardware synthesizer. The owner is an experienced software developer and
new to electronics: explain hardware steps plainly, and warn before anything that can break
a board.

## Read first

- [specs/README.md](specs/README.md): the method. The spec comes before the code.
- [specs/architecture.md](specs/architecture.md): layers, pin map, I2C addresses, power.
- [CONTRIBUTING.md](CONTRIBUTING.md): code rules, and what stays out of this public repository.

## Commands

```bash
npm test                                    # unit tests (PlatformIO, native)
npm run spec:lint                           # specs, documents, content rules
cd firmware && pio run                      # build
cd firmware && pio run --target upload      # build and upload
cd firmware && pio device monitor           # serial monitor
```

## Keep in mind

- Use `/feature` or `/fix` to start a change. The guard blocks production code without a spec.
- Check pins and addresses in the architecture before using a new one, and add it there.
- A passing build says nothing about the sound. Ask the owner to do the relevant steps of
  [the hardware checklist](specs/recipes/check-on-hardware.md), and report what wasn't checked.
- Never commit personal information, prices, or order and delivery details.
