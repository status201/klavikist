# Recipe: add a screen

```yaml
id: add-a-screen
status: implemented
version: 1
related:
  - ../features/display
```

Use this when the display needs a page with a new purpose.

## Steps

1. Describe in [`display.md`](../features/display.md) what it shows and when it is visible.
2. Add it to `ScreenId`, and put the rule for showing it in `ScreenSelector`, with tests.
3. Create a class in `firmware/src/display` that implements `Screen`. Pass the state it
   reads to the constructor, as constant references.
4. Create it in `main.cpp` and add it to `UserInterface`.
5. Do the display part of [the hardware checklist](check-on-hardware.md).

## Gotchas

- `draw()` starts with an empty frame, and has to set the font before drawing text.
- Use the helpers in `Canvas.h` for meters, inverted bars and aligned text.
