#!/usr/bin/env node
// GTTS library foundation + gtts:events tests: generator validation failures,
// strict declaration checking, generated drift, permission imports and example
// coverage. Runs standalone without gtts-vm. Uses the gtts:events slice so
// it stays independent of sibling modules that may be mid-edit.
import { spawnSync } from 'node:child_process';
import { cpSync, mkdirSync, mkdtempSync, readFileSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import {
  apiDir, examplesRoot, generatedFiles, loadManifest, validateManifest,
} from '../manifest.mjs';
import {
  checkDataPath, checkExamples, checkGeneratedSync, checkModPermissions, checkStrictDeclarations, parseModToml,
} from '../check.mjs';
import { generate, renderAll } from '../gen.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const repoRoot = resolve(here, '..', '..', '..', '..');
const fullManifest = loadManifest();
const manifest = JSON.parse(JSON.stringify(fullManifest));
manifest.modules = manifest.modules.filter((m) => m.id === 'gtts:events');
let failures = 0;
let checks = 0;
function check(cond, message) {
  checks++;
  if (!cond) {
    failures++;
    console.error('FAIL: ' + message);
  }
}

function clone(value) {
  return JSON.parse(JSON.stringify(value));
}

function eventsModule(m) {
  return m.modules.find((mod) => mod.id === 'gtts:events');
}

function writeOutputs(manifestToWrite, root, dir) {
  mkdirSync(dir, { recursive: true });
  const outputs = renderAll(manifestToWrite, root);
  for (const name of generatedFiles) writeFileSync(join(dir, name), outputs[name]);
  return outputs;
}

// 1. Manifest validation passes and catches malformed entries.
check(validateManifest(fullManifest).length === 0, 'full manifest validates');
check(validateManifest(manifest).length === 0, 'events manifest validates');

let bad = clone(manifest);
eventsModule(bad).functions.push(clone(eventsModule(bad).functions[0]));
check(validateManifest(bad).some((e) => e.includes('duplicate function')), 'duplicate function rejected');

bad = clone(manifest);
eventsModule(bad).functions[0].summary = '';
check(validateManifest(bad).some((e) => e.includes('summary is required')), 'undocumented function rejected');

bad = clone(manifest);
eventsModule(bad).functions[0].description = '';
check(validateManifest(bad).some((e) => e.includes('description is required')), 'function without description rejected');

bad = clone(manifest);
eventsModule(bad).functions[0].returns.type = 'AdhocGame.Car';
check(validateManifest(bad).some((e) => e.includes('game script classes')), 'game class leak rejected');

bad = clone(manifest);
eventsModule(bad).functions[0].params[0].type = 'any';
check(validateManifest(bad).some((e) => e.includes('any is not allowed')), 'any in signature rejected');

bad = clone(manifest);
eventsModule(bad).functions[0].errors = ['not_documented'];
check(validateManifest(bad).some((e) => e.includes('not in module errorCodes')), 'unknown error code rejected');

bad = clone(manifest);
eventsModule(bad).functions[0].example = 'events/other';
check(validateManifest(bad).some((e) => e.includes('example must be')), 'non-canonical example path rejected');

// 2. Missing example is detected by checkExamples.
{
  const dir = mkdtempSync(join(tmpdir(), 'gtts-ex-'));
  const res = checkExamples(manifest, dir);
  check(res.errors.some((e) => e.includes('missing example for gtts:events.on')), 'missing example detected');
  check(res.errors.filter((e) => e.startsWith('missing example')).length === 3, 'every function has one example');
  const good = checkExamples(manifest, examplesRoot);
  check(good.errors.length === 0, 'event examples present and complete');
}

// 3. Generated outputs sync and drift detection.
{
  const dir = mkdtempSync(join(tmpdir(), 'gtts-api-'));
  writeOutputs(manifest, examplesRoot, dir);
  check(checkGeneratedSync(manifest, examplesRoot, dir).length === 0, 'fresh output has no drift');
  writeFileSync(join(dir, 'gtts.d.ts'), readFileSync(join(dir, 'gtts.d.ts'), 'utf8') + '\n// edited\n');
  const drift = checkGeneratedSync(manifest, examplesRoot, dir);
  check(drift.length === 1 && drift[0] === 'gtts.d.ts', 'edited generated file detected as drift');
  const genCheck = spawnSync(process.execPath, [resolve(repoRoot, 'tools', 'gtts', 'lib', 'gen.mjs'), '--check'], {
    cwd: repoRoot, encoding: 'utf8',
  });
  check(genCheck.status === 0, 'gen.mjs --check exits 0: ' + genCheck.stdout + genCheck.stderr);
  const noExampleDir = mkdtempSync(join(tmpdir(), 'gtts-noex-'));
  const genNoExample = generate(manifest, { outDir: dir, root: noExampleDir, log: () => {} });
  check(genNoExample.ok === false, 'generator fails when an export lacks an example');
  const badDocs = clone(manifest);
  eventsModule(badDocs).functions[0].summary = '';
  check(validateManifest(badDocs).length > 0, 'generator input validation rejects exports without docs');
  // Committed generated files must contain the events slice in sync.
  const committed = readFileSync(join(apiDir, 'gtts.d.ts'), 'utf8');
  check(committed.includes('declare module "gtts:events"'), 'api/gtts.d.ts has gtts:events');
}

// 4. Strict TypeScript checking passes on declarations + examples and fails on errors.
{
  const dir = mkdtempSync(join(tmpdir(), 'gtts-api-'));
  writeOutputs(manifest, examplesRoot, dir);
  const diags = checkStrictDeclarations(manifest, examplesRoot, [], dir);
  check(diags.length === 0, 'strict declarations + examples have 0 diagnostics: ' + diags.slice(0, 2).join('; '));
  const badFile = join(dir, 'bad.ts');
  writeFileSync(badFile, 'const wrong: int = "not a number";\n');
  const diagsBad = checkStrictDeclarations(manifest, examplesRoot, [badFile], dir);
  check(diagsBad.some((d) => d.includes('TS2322')), 'strict check catches type error');
  const ignoreFile = join(dir, 'ignore-result.ts');
  writeFileSync(ignoreFile, [
    'import { on } from "gtts:events";',
    'import type { EventPayload, EventsResult } from "gtts:events";',
    'function h(p: EventPayload): EventsResult<nil> { return { ok: true, value: null }; }',
    'export const x: int = on("game_start", h);',
    '',
  ].join('\n'));
  const diags2 = checkStrictDeclarations(manifest, examplesRoot, [ignoreFile], dir);
  check(diags2.some((d) => d.includes('EventsResult')), 'result envelope is enforced by the type checker');
}

// 5. Unsafe import requires manifest permission (and unsafe = true).
{
  const modDir = (name) => resolve(here, 'fixtures', 'mods', name);
  const unsafeModule = {
    id: 'gtts:unsafe/fs',
    key: 'unsafeFs',
    exampleDir: 'unsafe-fs',
    title: 'Unsafe FS fixture',
    description: 'Fixture module for permission checks.',
    path: 'live',
    permissions: ['fs'],
    unsafe: true,
    nativePrefix: 'gtts_unsafe_fs',
    errorCodes: [{ code: 'denied', when: 'access denied' }],
    types: [],
    functions: [{
      name: 'read',
      summary: 'Read a file.',
      description: 'Fixture read function.',
      path: 'live',
      params: [{ name: 'path', type: 'string', doc: 'path' }],
      returns: { type: 'string', doc: 'contents' },
      errors: ['denied'],
      native: 'gtts_unsafe_fs_read',
      example: 'unsafe-fs/read',
    }],
  };
  const withUnsafe = clone(manifest);
  withUnsafe.modules.push(unsafeModule);
  check(validateManifest(withUnsafe).length === 0, 'unsafe test module validates');

  const noPerm = checkModPermissions(withUnsafe, modDir('unsafe-no-permission'));
  check(noPerm.some((e) => e.includes('without declared permission "fs"')), 'missing permission diagnostic');
  const withPerm = checkModPermissions(withUnsafe, modDir('unsafe-with-permission'));
  check(withPerm.length === 0, 'declared permission + unsafe accepted');

  // CLI check exits 1 for the no-permission mod, 0 for the permitted mod.
  const tmp = mkdtempSync(join(tmpdir(), 'gtts-perm-'));
  const tmpExamples = join(tmp, 'examples');
  cpSync(join(examplesRoot, 'events'), join(tmpExamples, 'events'), { recursive: true });
  mkdirSync(join(tmpExamples, 'unsafe-fs'), { recursive: true });
  writeFileSync(join(tmpExamples, 'unsafe-fs', 'read.ts'), [
    'import { read } from "gtts:unsafe/fs";',
    'import type { UnsafeFsResult } from "gtts:unsafe/fs";',
    'export function run(): GttsExampleResult {',
    '  const r = read("x");',
    '  if (!r.ok) {',
    '    if (r.code !== "denied") { return { ok: false, code: "bad", message: "wrong code" }; }',
    '    return { ok: true, value: null };',
    '  }',
    '  return { ok: true, value: null };',
    '}',
    '',
  ].join('\n'));
  const tmpManifestPath = join(tmp, 'manifest.json');
  writeFileSync(tmpManifestPath, JSON.stringify(withUnsafe, null, 2));
  const tmpApi = join(tmp, 'api');
  writeOutputs(withUnsafe, tmpExamples, tmpApi);

  const r1 = spawnSync(process.execPath, [
    resolve(repoRoot, 'tools', 'gtts', 'lib', 'check.mjs'),
    '--manifest', tmpManifestPath, '--examples', tmpExamples, '--api', tmpApi,
    '--mod', modDir('unsafe-no-permission'), '--quiet',
  ], { cwd: repoRoot, encoding: 'utf8' });
  check(r1.status === 1, 'check.mjs missing-permission mod exits 1 (got ' + r1.status + ')');
  check(r1.stderr.includes('without declared permission'), 'missing-permission diagnostic printed: ' + r1.stderr);
  const r2 = spawnSync(process.execPath, [
    resolve(repoRoot, 'tools', 'gtts', 'lib', 'check.mjs'),
    '--manifest', tmpManifestPath, '--examples', tmpExamples, '--api', tmpApi,
    '--mod', modDir('unsafe-with-permission'), '--quiet',
  ], { cwd: repoRoot, encoding: 'utf8' });
  check(r2.status === 0, 'check.mjs permitted mod exits 0 (got ' + r2.status + ' ' + r2.stderr + ')');
}

// 6. mod.toml parser used by permission checks.
{
  const parsed = parseModToml('unsafe = true\npermissions = ["fs", "json"]\n');
  check(parsed.unsafe === true && parsed.permissions.length === 2 && parsed.permissions[1] === 'json', 'mod.toml parser');
}

// 7. gtts:data is build-only and has no live runtime native.
{
  check(checkDataPath(fullManifest).length === 0, 'data path check passes');
  const badData = clone(fullManifest);
  const dataMod = badData.modules.find((m) => m.id === 'gtts:data');
  dataMod.functions[0].path = 'live';
  check(checkDataPath(badData).some((e) => e.includes('path must be "build"')), 'live data function rejected');
  // The data entry fixtures compile with the gtts:data declarations.
  for (const fixture of ['gtts-data/scripts/data.ts', 'gtts-cars/scripts/main.ts',
                         'gtts-gameplay/scripts/main.ts', 'gtts-career/scripts/main.ts']) {
    const out = join(mkdtempSync(join(tmpdir(), 'gtts-fix-')), 'out.adc');
    const r = spawnSync(process.execPath, [
      resolve(repoRoot, 'tools', 'gtts', 'gtts.mjs'), 'build',
      resolve(repoRoot, 'mods', 'fixtures', fixture), '-o', out, '--mode', 'mod', '--json',
    ], { cwd: repoRoot, encoding: 'utf8' });
    check(r.status === 0, 'fixture compiles: ' + fixture + ' ' + (r.stdout || r.stderr));
  }
}

console.log(`gtts lib foundation tests: checks=${checks} failures=${failures}`);
if (failures) process.exitCode = 1;
