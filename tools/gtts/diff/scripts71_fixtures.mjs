#!/usr/bin/env node
// Generate direct function-level fixtures for every top-level function of all 71 game scripts.
// Used by run.mjs --suite scripts71 to execute scripts on gtts-vm and feed instruction PCs
// into the decompiler CFG basic-block coverage report.
import { readFileSync, writeFileSync, mkdirSync, readdirSync, statSync, existsSync } from 'node:fs';
import { join, dirname, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseModule } from '../../adhoc/lib/adc.mjs';
import { OPCODES } from '../../adhoc/lib/opcodes.mjs';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..');

export function listScriptFiles(baseDir = join(repoRoot, 'extracted', 'vol')) {
  const out = [];
  const walk = (dir) => {
    for (const name of readdirSync(dir).sort()) {
      const full = join(dir, name);
      if (statSync(full).isDirectory()) walk(full);
      else if (name.endsWith('.adc')) out.push(full);
    }
  };
  walk(baseDir);
  return out.sort();
}

export const EXTRA_FIXTURES_FILE = resolve(here, 'scripts71_extra_fixtures.json');

// Extra direct fixtures proven by three-engine PASS in scripts71_expand.mjs.
// The manifest holds the full fixture spec + coverage frame; generated files are
// rehydrated into outDir so the normal suite runs them like baseline fixtures.
export function generateExtraFixtures({ outDir = join(repoRoot, 'work', 'gtts-diff', 'scripts71-fixtures'), manifestFile = EXTRA_FIXTURES_FILE, baseDir = join(repoRoot, 'extracted', 'vol') } = {}) {
  if (!existsSync(manifestFile)) return [];
  const manifest = JSON.parse(readFileSync(manifestFile, 'utf8'));
  if (manifest.schemaVersion !== 1 || !Array.isArray(manifest.fixtures)) {
    throw new Error('bad scripts71_extra_fixtures manifest (expected schemaVersion 1 and fixtures[])');
  }
  mkdirSync(outDir, { recursive: true });
  const out = [];
  for (const item of manifest.fixtures) {
    const fixture = item?.fixture;
    if (!fixture || fixture.fixtureFormat !== 'gtts-fixture-v1' || typeof fixture.name !== 'string' || !fixture.entry) {
      throw new Error(`bad extra fixture entry: ${item?.fixture?.name ?? JSON.stringify(item).slice(0, 80)}`);
    }
    const fixtureFile = join(outDir, `${fixture.name}.json`);
    writeFileSync(fixtureFile, JSON.stringify(fixture, null, 2) + '\n');
    const script = item.script || String(fixture.module || '').replace(/^extracted\/vol\//, '');
    const frame = item.frame || fixture.entry.frame || 'root';
    const coverageFrame = item.coverageFrame || String(frame).replace(/^root\//, '');
    const moduleAbs = resolve(repoRoot, fixture.module);
    if (!existsSync(moduleAbs)) throw new Error(`extra fixture module not found: ${fixture.module}`);
    out.push({ fixture, fixtureFile, script, frame, coverageFrame, moduleAbs, extra: true });
  }
  return out;
}

export function generateScriptFixtures({ baseDir = join(repoRoot, 'extracted', 'vol'), outDir = join(repoRoot, 'work', 'gtts-diff', 'scripts71-fixtures'), includeExtra = true, manifestFile = EXTRA_FIXTURES_FILE } = {}) {
  mkdirSync(outDir, { recursive: true });
  const fixtures = [];
  for (const file of listScriptFiles(baseDir)) {
    const rel = relative(baseDir, file).replaceAll('\\', '/');
    const ir = parseModule(new Uint8Array(readFileSync(file)));
    const safeScript = rel.replaceAll('/', '__').replace(/\.adc$/, '').replace(/[^A-Za-z0-9_.-]/g, '_');
    ir.root.instructions.forEach((ins, idx) => {
      if (ins.op !== 0x0a) return; // FUNCTION_DEFINE at module top level
      const name = ins.operands?.name;
      if (typeof name !== 'string' || !ins.child) return;
      const safeName = name.replace(/[^A-Za-z0-9_.-]/g, '_');
      const fixtureName = `s71_${safeScript}_${idx}_${safeName}`;
      const args = (ins.child.params || []).map(() => ({ t: 'nil' }));
      const fixture = {
        fixtureFormat: 'gtts-fixture-v1',
        name: fixtureName,
        kind: 'direct',
        module: `extracted/vol/${rel}`,
        entry: { frame: `root/${idx}:${OPCODES[ins.op].name}`, name },
        args,
        natives: [],
        setup: { objects: {}, roots: {}, moduleScope: true },
        trace: { mode: 'boundary' },
      };
      const fixtureFile = join(outDir, `${fixtureName}.json`);
      writeFileSync(fixtureFile, JSON.stringify(fixture, null, 2) + '\n');
      fixtures.push({ fixture, fixtureFile, script: rel, frame: fixture.entry.frame, coverageFrame: `root/${idx}:${OPCODES[ins.op].name}`.replace(/^root\//, ''), moduleAbs: file });
    });
  }
  if (includeExtra) fixtures.push(...generateExtraFixtures({ outDir, manifestFile, baseDir }));
  return fixtures;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const fixtures = generateScriptFixtures();
  const scripts = new Set(fixtures.map((f) => f.script));
  console.log(`generated=${fixtures.length} scripts=${scripts.size}`);
}
