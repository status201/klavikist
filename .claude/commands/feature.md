---
description: Build a feature spec-first
argument-hint: <short description>
---
Build this feature spec-first: $ARGUMENTS

1. Read `specs/architecture.md` and the nearest feature spec.
2. Create or update the spec in `specs/features/` from `_feature-template.md`, with
   `status: draft`. Add a new spec to the folder map in `specs/README.md`.
3. Show the spec and wait for approval. Then set `status: active`.
4. Write the code, with a test for every scenario that doesn't need hardware.
5. Run `npm test`, `npm run spec:lint` and the firmware build.
6. Make the spec match what was built, set `status: implemented`, and update `CHANGELOG.md`.
7. List the steps of `specs/recipes/check-on-hardware.md` that the owner should do.
