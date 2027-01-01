#!/usr/bin/env node
// Enforces the procedure in specs/README.md.
//
//   pretool  Claude Code hook: stops an edit of production code while no spec has changed
//   stop     Claude Code hook: checks the uncommitted changes as a whole
//   ci       checks a pull request against BASE_REF
//
// Exit code 2 blocks a hook and shows the message to the agent.

import { existsSync, readFileSync } from 'node:fs';
import path from 'node:path';

import { ROOT, git, lines, read, uncommittedFiles } from './lib/repository.mjs';
import { isProductionCode, isSpec, lacksSpec, lacksVersionBump } from './lib/sdd-rules.mjs';

const NO_SPEC = 'Production code changed without a spec. Write the spec first, see specs/README.md.';

const isSkippedLocally = () => existsSync(path.join(ROOT, '.sdd-skip'));

function isNewSince(base, file) {
  return lines(git('ls-tree', '--name-only', base, '--', file)).length === 0;
}

function findProblems(changedFiles, base) {
  const outdated = changedFiles
    .filter((file) => isSpec(file) && file.startsWith('specs/features/') && existsSync(path.join(ROOT, file)))
    .filter((file) => !isNewSince(base, file) && lacksVersionBump(git('show', `${base}:${file}`), read(file)))
    .map((file) => `${file}: the contract changed, so its version must go up.`);
  return lacksSpec(changedFiles) ? [NO_SPEC, ...outdated] : outdated;
}

function block(problems, exitCode) {
  if (problems.length === 0) return;
  console.error(problems.join('\n'));
  process.exit(exitCode);
}

const modes = {
  pretool() {
    const editedFile = JSON.parse(readFileSync(0, 'utf8')).tool_input?.file_path ?? '';
    const file = path.relative(ROOT, editedFile).replaceAll(path.sep, '/');
    if (isSkippedLocally() || !isProductionCode(file)) return;
    block(lacksSpec([file, ...uncommittedFiles()]) ? [NO_SPEC] : [], 2);
  },

  stop() {
    if (!isSkippedLocally()) block(findProblems(uncommittedFiles(), 'HEAD'), 2);
  },

  ci() {
    const base = git('merge-base', process.env.BASE_REF, 'HEAD').trim();
    if (git('log', '--format=%B', `${base}..HEAD`).includes('[skip-sdd]')) return;
    block(findProblems(lines(git('diff', '--name-only', base, 'HEAD')), base), 1);
  },
};

const run = modes[process.argv[2]];
if (!run) {
  console.error(`Usage: sdd-guard.mjs ${Object.keys(modes).join(' | ')}`);
  process.exit(1);
}
run();
