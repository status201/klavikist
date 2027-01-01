# ADR-004: One encoder below each display column

```yaml
id: adr-004-one-encoder-per-column
status: accepted
date: 2027-01-01
related:
  - ../features/display
  - ../architecture
```

## Context

The display shows four parameters in four columns. The panel gets encoders next to its pots.
Their place decides whether a player has to read labels or simply reaches out.

## Decision

A row of four encoders sits directly below the display, one below each column. A fifth
encoder changes the page.

## Alternatives considered

- **One encoder that selects and changes**: rejected because every change would take several
  actions.
- **The four encoders in the left deck**: rejected because the eye would lose the link with
  the columns.

## Consequences

- **Good:** hand and eye are in the same place, and every page works in the same way.
- **Trade-off:** each page has at most four parameters.
