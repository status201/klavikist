// What a correct spec, document or text file looks like. Every rule takes a file
// ({ path, text }) and a context ({ exists }) and returns a list of problems.

import path from 'node:path';

const STATUSES = {
  spec: /^(draft|active|implemented)$/,
  decision: /^(proposed|accepted|deprecated|superseded by adr-\d{3}-[a-z0-9-]+)$/,
};

const SECTIONS = {
  feature: ['Background', 'Requirements', 'Technical design', 'Scenarios'],
  recipe: ['Steps'],
  decision: ['Context', 'Decision', 'Alternatives considered', 'Consequences'],
  architecture: ['Firmware layers', 'Pin map', 'I2C addresses'],
};

export function kindOf(file) {
  const name = path.posix.basename(file);
  if (name.startsWith('_') || name === 'README.md') return null;
  if (file === 'specs/architecture.md') return 'architecture';
  const [root, folder] = file.split('/');
  if (root !== 'specs') return null;
  return { features: 'feature', recipes: 'recipe', decisions: 'decision' }[folder] ?? null;
}

const field = (text, name) => text.match(new RegExp(`^${name}: (.+)$`, 'm'))?.[1].trim();

export function checkMetadata({ path: file, text }) {
  const kind = kindOf(file);
  if (!kind) return [];
  const problems = [];
  const expectedId = path.posix.basename(file, '.md');
  const allowedStatus = kind === 'decision' ? STATUSES.decision : STATUSES.spec;
  if (field(text, 'id') !== expectedId) problems.push(`id must be "${expectedId}"`);
  if (!allowedStatus.test(field(text, 'status') ?? '')) problems.push('status is missing or unknown');
  if (kind !== 'decision' && !/^\d+$/.test(field(text, 'version') ?? '')) problems.push('version must be an integer');
  return problems;
}

export function checkSections({ path: file, text }) {
  const headings = new Set([...text.matchAll(/^## (.+)$/gm)].map((match) => match[1]));
  return (SECTIONS[kindOf(file)] ?? [])
    .filter((heading) => !headings.has(heading))
    .map((heading) => `section "${heading}" is missing`);
}

/** Every scenario must say which test or checklist proves it. */
export function checkScenarios({ path: file, text }, { exists }) {
  if (kindOf(file) !== 'feature') return [];
  return text
    .split(/^Scenario: /m)
    .slice(1)
    .flatMap((scenario) => {
      const name = scenario.split('\n', 1)[0];
      const proof = scenario.match(/^# (?:pinned by|checked on hardware): (\S+)$/m)?.[1];
      if (!proof) return [`scenario "${name}" has no proof line`];
      return exists(proof) ? [] : [`scenario "${name}" points to ${proof}, which doesn't exist`];
    });
}

export function checkSources({ path: file, text }, { exists }) {
  if (!kindOf(file)) return [];
  return [...text.matchAll(/^ {2}- (firmware\/\S+)$/gm)]
    .map((match) => match[1])
    .filter((source) => !exists(source))
    .map((source) => `source ${source} doesn't exist`);
}

export function checkLinks({ path: file, text }, { exists }) {
  if (!file.endsWith('.md')) return [];
  return [...text.matchAll(/\]\((?!https?:|#)([^)#\s]+)(?:#[^)]*)?\)/g)]
    .map((match) => match[1])
    .filter((target) => !exists(path.posix.join(path.posix.dirname(file), target)))
    .map((target) => `link to ${target} is broken`);
}

/** Documents outside specs/ name their audience. The README does so in its documentation map. */
export function checkAudience({ path: file, text }) {
  const isDocument = file.endsWith('.md') && file !== 'README.md' && !/^(specs|\.claude)\//.test(file);
  return isDocument && !/^\*Audience: .+/m.test(text) ? ['audience is missing below the title'] : [];
}

export function checkContent({ text }) {
  const problems = [];
  if (/[\w.+-]+@[\w-]+\.[a-z]{2,}/i.test(text)) problems.push('contains an e-mail address');
  if (/[\u20ac\u00a3]|\bEUR\b|\$\s?\d+[.,]\d{2}\b/.test(text)) problems.push('contains an amount of money');
  return problems;
}

export const FILE_RULES = [
  checkMetadata,
  checkSections,
  checkScenarios,
  checkSources,
  checkLinks,
  checkAudience,
  checkContent,
];

/** Requirement slugs are well-formed, and unique in the whole repository. */
export function checkRequirementIds(files) {
  const owners = new Map();
  const problems = [];
  for (const { path: file, text } of files.filter((candidate) => kindOf(candidate.path) === 'feature')) {
    for (const [, id] of text.matchAll(/^- \*\*(REQ-[^*]+)\*\*/gm)) {
      if (!/^REQ-[a-z][a-z0-9]*(-[a-z0-9]+)+$/.test(id)) problems.push(`${file}: ${id} is not a kebab-case slug`);
      if (owners.has(id)) problems.push(`${file}: ${id} already exists in ${owners.get(id)}`);
      owners.set(id, file);
    }
  }
  return problems;
}

/** Every spec is in the folder map, every decision in its index, every document in the map. */
export function checkIndexes(files) {
  const textOf = (wanted) => files.find((file) => file.path === wanted)?.text ?? '';
  const missingFrom = (index, wanted, label) =>
    wanted.filter((entry) => !textOf(index).includes(label(entry))).map((entry) => `${index}: ${entry} is not listed`);

  const paths = files.map((file) => file.path);
  const specs = paths.filter((file) => kindOf(file));
  const documents = paths.filter((file) => file.endsWith('.md') && file !== 'README.md' && !/^(specs|\.claude)\//.test(file));
  return [
    ...missingFrom('specs/README.md', specs, (file) => path.posix.basename(file)),
    ...missingFrom('specs/decisions/README.md', specs.filter((file) => kindOf(file) === 'decision'), (file) => path.posix.basename(file)),
    ...missingFrom('README.md', documents, (file) => `(${file})`),
  ];
}
