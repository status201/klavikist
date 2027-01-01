import assert from 'node:assert/strict';
import { test } from 'node:test';

import { lacksSpec, lacksVersionBump } from './sdd-rules.mjs';

const spec = (version, requirement, scenario = 'same') =>
  `version: ${version}\n## Requirements\n${requirement}\n## Scenarios\n${scenario}\n`;

test('production code needs a spec in the same change', () => {
  assert.equal(lacksSpec(['firmware/src/main.cpp']), true);
  assert.equal(lacksSpec(['firmware/src/main.cpp', 'specs/features/startup.md']), false);
});

test('tests and documents need no spec', () => {
  assert.equal(lacksSpec(['firmware/test/test_note/test_note.cpp', 'README.md']), false);
});

test('a template does not count as a spec', () => {
  assert.equal(lacksSpec(['firmware/lib/a.cpp', 'specs/features/_feature-template.md']), true);
});

test('a changed contract needs a higher version', () => {
  assert.equal(lacksVersionBump(spec(1, 'old'), spec(1, 'new')), true);
  assert.equal(lacksVersionBump(spec(1, 'old'), spec(2, 'new')), false);
});

test('a changed scenario keeps its version', () => {
  assert.equal(lacksVersionBump(spec(1, 'same', 'old'), spec(1, 'same', 'new')), false);
});
