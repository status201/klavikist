import assert from 'node:assert/strict';
import { test } from 'node:test';

import * as rules from './lint-rules.mjs';

const everythingExists = { exists: () => true };
const nothingExists = { exists: () => false };
const feature = (text) => ({ path: 'specs/features/example.md', text });

test('metadata must match the file name', () => {
  assert.deepEqual(rules.checkMetadata(feature('id: example\nstatus: draft\nversion: 1\n')), []);
  assert.equal(rules.checkMetadata(feature('id: other\nstatus: done\n')).length, 3);
});

test('a scenario needs a proof that exists', () => {
  const pinned = feature('Scenario: a\n# pinned by: firmware/test/a.cpp\n');
  assert.deepEqual(rules.checkScenarios(pinned, everythingExists), []);
  assert.equal(rules.checkScenarios(pinned, nothingExists).length, 1);
  assert.equal(rules.checkScenarios(feature('Scenario: a\n'), everythingExists).length, 1);
});

test('broken links are found, and web links are left alone', () => {
  assert.equal(rules.checkLinks(feature('[a](b.md#c)'), nothingExists).length, 1);
  assert.deepEqual(rules.checkLinks(feature('[a](https://example.org)'), nothingExists), []);
});

test('a document outside specs names its audience', () => {
  assert.equal(rules.checkAudience({ path: 'docs/a.md', text: '# A\n' }).length, 1);
  assert.deepEqual(rules.checkAudience({ path: 'docs/a.md', text: '# A\n\n*Audience: players.*\n' }), []);
});

test('e-mail addresses and amounts of money are refused', () => {
  const address = ['someone', 'example.org'].join('@');
  const amount = `${String.fromCodePoint(0x20ac)} 10`;
  assert.equal(rules.checkContent({ text: address }).length, 1);
  assert.equal(rules.checkContent({ text: amount }).length, 1);
  assert.deepEqual(rules.checkContent({ text: 'lib_deps = olikraus/U8g2@^2.36.0, ${{ x }}, $1' }), []);
});

test('requirement ids are unique slugs', () => {
  const duplicate = { path: 'specs/features/other.md', text: '- **REQ-same-slug**: b' };
  assert.equal(rules.checkRequirementIds([feature('- **REQ-same-slug**: a'), duplicate]).length, 1);
  assert.equal(rules.checkRequirementIds([feature('- **REQ-1**: a')]).length, 1);
});
