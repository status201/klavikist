# Klavikist

DIY 8-voice hardware synthesizer in a wooden cabinet, built around a Teensy 4.1 and a
KeyStep 37: firmware, wiring and build plans.

![Exploded view of the cabinet, with every part pulled out of its place](docs/images/exploded-view.jpg)

![Screens of the synthesizer](docs/images/screens.png)

## Status

| Part | State |
|---|---|
| Keyboard, sound engine, effects and headphones | Working prototype |
| Display | Working prototype |
| Cabinet | Designed, not built yet |
| Panel with pots, encoders and switches | Designed, not in the firmware yet |
| Amplifier | Powers up, filters not set yet |
| Speakers | Designed, not connected yet |

## Documentation map

Each document owns one subject and is written for one audience. If you find the same thing
in two places, the copy that isn't listed here as its owner is the one to delete.

| Document | Owns | Audience |
|---|---|---|
| **README.md** (this file) | What Klavikist is, its status, and where to find things | First-time visitors |
| [docs/playing.md](docs/playing.md) | How to play it and change the sound | Players |
| [docs/wiring.md](docs/wiring.md) | Connecting the electronics of the prototype | Builders, without electronics experience |
| [docs/getting-started.md](docs/getting-started.md) | Building, uploading and testing the firmware | Builders and contributors |
| [hardware/README.md](hardware/README.md) | The cabinet: drawings, assembly manual and CNC files | Woodworkers and CNC workshops |
| [CONTRIBUTING.md](CONTRIBUTING.md) | Workflow, code rules, and what stays out of this repository | Contributors |
| [CLAUDE.md](CLAUDE.md) | Instructions for working in this repository | AI agents |
| [CHANGELOG.md](CHANGELOG.md) | What changed | Everyone |
| [specs/](specs/README.md) | How the synthesizer must behave, and why | Contributors and AI agents |

`specs/` is the source of truth. When a document and a spec disagree, the spec wins.

Files whose name ends in `-nl` are in Dutch. Everything else is in English.

## License

[MIT](LICENSE). The handwriting in the exploded view is the font Architects Daughter, under the
[SIL Open Font License](tools/exploded-view/fonts/LICENSE).
