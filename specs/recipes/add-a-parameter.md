# Recipe: add a sound parameter

```yaml
id: add-a-parameter
status: implemented
version: 1
related:
  - ../features/sound-parameters
```

Use this when a new knob has to change something in the sound.

## Steps

1. Add the parameter to [`sound-parameters.md`](../features/sound-parameters.md), and its
   effect to the spec that owns the sound.
2. Add the id to `ParameterId` and one row to the table in `Parameter.cpp`.
3. Add a `case` to `SynthEngine::applyParameter()`.
4. Run the tests. They check the table order, control number, name length and range of every row.
5. Do the knob part of [the hardware checklist](check-on-hardware.md).

## Gotchas

- Parameters come in banks of four. A new bank also needs a name in `BANK_NAMES`.
- The KeyStep only sends 16 control numbers. More parameters need the knobs of the panel.
