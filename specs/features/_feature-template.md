# <Feature name>

```yaml
id: <filename without .md>
status: draft
version: 1
related:
  - ../architecture
source:
  - firmware/src/...
```

## Background

<!-- Why does this exist? Two to five sentences. -->

## Requirements

- **REQ-<kebab-slug>**: …

## Technical design

<!-- The public surface: classes, data shapes, order of things. Refer to symbols, not line numbers. -->

## Scenarios

```gherkin
Scenario: <what good looks like>
  Given <state>
  When <action>
  Then <outcome>
# pinned by: firmware/test/...
```

## Open questions

<!-- Delete this section when there are none. -->
