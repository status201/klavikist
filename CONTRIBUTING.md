# Contributing

*Audience: everyone who changes something in this repository.*

## Workflow

1. Create a branch from `main`.
2. Write or change the spec first. The procedure is in [specs/README.md](specs/README.md#procedure).
3. Make the change, with tests for its scenarios.
4. Run `npm test` and `npm run spec:lint`.
5. Do the parts of [the hardware checklist](specs/recipes/check-on-hardware.md) that the
   change touches.
6. Add a line to [CHANGELOG.md](CHANGELOG.md) and open a pull request.

The maintainer may commit documents, simple features and simple bug fixes straight to `main`.
Steps 2 to 5 still apply.

## Code

- **SOLID.** A class has one reason to change. It receives what it needs, and depends on the
  smallest interface that does the job. The layers are in [the architecture](specs/architecture.md#firmware-layers).
- **DRY.** Every fact has one home. Adding a parameter is one row in one table.
- **English** for names, comments, messages and commits.
- **Names over comments.** A comment says why, or gives a unit. It doesn't repeat the code.
- No unexplained numbers: use a named constant with its unit, such as `FRAME_INTERVAL_MS`.
- No warnings, no dead code, no code "for later".
- Logic without hardware goes into `klavikist_core`, with a test.
- Nothing in the main loop blocks or allocates memory.

## Documents

- Every document has one subject and one audience. Both are listed in
  [the documentation map](README.md#documentation-map).
- Outside `specs/`, a document names its audience right below its title.

## What stays out

This repository is public. These things don't belong in it, also not in images, file
properties or commit messages:

- **Personal information:** names, addresses, e-mail addresses, phone numbers.
- **Prices**, in any currency.
- **Orders and logistics:** shops, quotes, order lists, deliveries, what someone has in stock.
- **Work of others:** datasheets and manuals of manufacturers. Link to them instead.

`npm run spec:lint` finds e-mail addresses and amounts of money in text files. It can't
judge the rest, so look for yourself before you commit.
