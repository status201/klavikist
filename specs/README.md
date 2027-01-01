# Specs: Spec-Driven Development for Klavikist

`specs/` is the source of truth for how the synthesizer behaves. The spec comes first;
code follows from it. Specs are written for contributors and AI agents.

## Kinds of specs

| Folder | Answers | Template |
|---|---|---|
| [`architecture.md`](architecture.md) | How does the whole fit together? Read this first | |
| `features/` | *What* must it do? | [`_feature-template.md`](features/_feature-template.md) |
| `recipes/` | *How* do I make a recurring change? | [`_recipe-template.md`](recipes/_recipe-template.md) |
| `decisions/` | *Why* was it done like this? | [`_adr-template.md`](decisions/_adr-template.md) |

## Rules

- **One owner per fact.** A fact is stated in one spec; others link to it. Values that
  live in code, such as ranges and defaults, are linked by symbol, not copied.
- **Requirements** have a unique slug, `REQ-<kebab-slug>`, and say what must hold. Add
  one "Why:" sentence when it prevents someone from "fixing" a deliberate choice.
- **Scenarios** are written in Gherkin. Each one ends with a line that says what proves it:
  - `# pinned by: <path>` for an automated test;
  - `# checked on hardware: <path>` for something only ears, eyes or hands can judge.
    The path points to [the hardware checklist](recipes/check-on-hardware.md).
- **No history.** How something came to be belongs in the commit message and the changelog.
- **Status** of a feature: `draft` (being written), `active` (agreed, being built) or
  `implemented` (shipped).
- **Version** is an integer. It goes up when `## Requirements` or `## Technical design` changes.
- **ADRs are append-only.** To change an accepted decision, write a new ADR that supersedes it.

## Procedure

| Change | Steps |
|---|---|
| New feature or changed behaviour | Write the spec (`draft`) → human review (`active`) → code → tests → `implemented` |
| Bug | Spec wrong? Fix the spec first. Code wrong? Add a scenario that catches it. Then fix the code |
| Refactor | Keep the spec and its tests unchanged and green |

A change to production code (`firmware/src/**`, `firmware/lib/**`) needs a changed spec in
the same change. `scripts/sdd-guard.mjs` enforces that, both as a Claude Code hook and in
CI. For a refactor or a trivial change, create the ignored file `.sdd-skip` locally, and
put `[skip-sdd]` in the commit message.

`npm run spec:lint` checks the structure, the links, the test paths, the folder map below
and the [content rules](../CONTRIBUTING.md#what-stays-out).

## Folder map

```
specs/
  architecture.md                    layers, pin map, I2C addresses, power
  features/
    voice-engine.md                  eight voices, stealing, sustain, pitch, brightness
    sound-parameters.md              the 16 parameters and how knobs map to values
    effects.md                       delay and reverb
    midi-input.md                    what every MIDI message does
    display.md                       screens, and when each one is visible
    startup.md                       start sequence, missing hardware, beep
  recipes/
    add-a-parameter.md               a new knob with a sound behind it
    add-a-screen.md                  a new page on the display
    check-on-hardware.md             what to listen to and look at after a change
    redraw-the-exploded-view.md      the drawing in the README, after the cabinet changes
  decisions/
    adr-000-spec-driven-development.md
    adr-001-hardware-independent-core.md
    adr-002-display-in-rows.md
    adr-003-keystep-factory-settings.md
    adr-004-one-encoder-per-column.md
    adr-005-platformio.md
    adr-006-separate-power-supplies.md
```
