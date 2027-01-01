---
description: Fix a bug spec-first
argument-hint: <what goes wrong>
---
Fix this bug spec-first: $ARGUMENTS

1. Find the spec that owns the behaviour.
2. If the spec is wrong, correct it. If the code is wrong, add a scenario that catches the bug.
3. Write a failing test for it, unless only hardware can show it.
4. Fix the cause, not the symptom.
5. Run `npm test`, `npm run spec:lint` and the firmware build, and update `CHANGELOG.md`.
