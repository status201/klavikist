// Access to the files and the Git state of this repository.

import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

export const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');

export function git(...args) {
  return execFileSync('git', args, { cwd: ROOT, encoding: 'utf8', stdio: ['ignore', 'pipe', 'pipe'] });
}

export function lines(text) {
  return text.split('\n').filter(Boolean);
}

/** Every file that is in the repository or about to be added, without deleted ones. */
export function projectFiles() {
  const deleted = new Set(lines(git('ls-files', '--deleted')));
  return lines(git('ls-files', '--cached', '--others', '--exclude-standard')).filter((file) => !deleted.has(file));
}

/** Files that differ from the last commit, including new ones. */
export function uncommittedFiles() {
  return [
    ...lines(git('diff', '--name-only', 'HEAD')),
    ...lines(git('ls-files', '--others', '--exclude-standard')),
  ];
}

export function read(file) {
  return readFileSync(path.join(ROOT, file), 'utf8');
}
