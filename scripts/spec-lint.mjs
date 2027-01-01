#!/usr/bin/env node
// Checks specs, documents and content rules. The rules are in lib/lint-rules.mjs.
// As a Claude Code hook ("hook"), exit code 2 shows the problems to the agent.

import { existsSync } from 'node:fs';
import path from 'node:path';

import { FILE_RULES, checkIndexes, checkRequirementIds } from './lib/lint-rules.mjs';
import { ROOT, projectFiles, read } from './lib/repository.mjs';

const TEXT_FILE = /(\.(c|cpp|h|ini|json|md|mjs|py|toml|txt|yml)|LICENSE)$/;

const context = { exists: (file) => existsSync(path.join(ROOT, file)) };
const files = projectFiles()
  .filter((file) => TEXT_FILE.test(file))
  .map((file) => ({ path: file, text: read(file) }));

const problems = [
  ...files.flatMap((file) => FILE_RULES.flatMap((rule) => rule(file, context).map((problem) => `${file.path}: ${problem}`))),
  ...checkRequirementIds(files),
  ...checkIndexes(files),
];

if (problems.length > 0) {
  console.error(problems.join('\n'));
  process.exit(process.argv[2] === 'hook' ? 2 : 1);
}
console.log(`${files.length} files checked, no problems found.`);
