// The rules of spec-driven development, as pure functions.

const PRODUCTION_CODE = /^firmware\/(src|lib)\//;
const SPEC = /^specs\/(architecture|features\/[^_].*|recipes\/[^_].*|decisions\/adr-.*)\.md$/;

export const isProductionCode = (file) => PRODUCTION_CODE.test(file);
export const isSpec = (file) => SPEC.test(file);

export function lacksSpec(changedFiles) {
  return changedFiles.some(isProductionCode) && !changedFiles.some(isSpec);
}

const section = (text, heading) => text.split(/^## /m).find((part) => part.startsWith(heading)) ?? '';
const contractOf = (text) => section(text, 'Requirements') + section(text, 'Technical design');
export const versionOf = (text) => Number(text.match(/^version: (\d+)$/m)?.[1] ?? NaN);

/** True when the contract of a feature changed but its version did not go up. */
export function lacksVersionBump(before, after) {
  return contractOf(before) !== contractOf(after) && !(versionOf(after) > versionOf(before));
}
