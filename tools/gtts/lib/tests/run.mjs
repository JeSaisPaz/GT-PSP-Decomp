#!/usr/bin/env node
// Compile and run every example of the selected GTTS modules.
// Uses the compiler today and the per-module JS test double to execute the
// example's exported run() (gt_adhoc_run --vm gtts is added when available).
import { spawnSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { createRequire } from 'node:module';
import { exampleFile, findModule, loadManifest, repoRoot } from '../manifest.mjs';
import { createModuleDouble } from './doubles.mjs';
import { parseModule } from '../../../../tools/adhoc/lib/adc.mjs';
import { walkFrames } from '../../../../tools/adhoc/lib/ir.mjs';
import { OPCODES } from '../../../../tools/adhoc/lib/opcodes.mjs';

const require = createRequire(new URL('../../../adhoc/package.json', import.meta.url));
const ts = require('typescript');
const here = dirname(fileURLToPath(import.meta.url));
const cli = resolve(repoRoot, 'tools', 'gtts', 'gtts.mjs');
const OPNAME = OPCODES.map((e) => e.name);

function compileExample(path, out, permissions = []) {
  const args = [cli, 'build', path, '-o', out, '--mode', 'mod', '--json'];
  if (permissions.length) args.push('--permissions', permissions.join(','));
  return spawnSync(process.execPath, args, {
    cwd: repoRoot,
    encoding: 'utf8',
  });
}

// The game's VM does not resolve an IMPORT alias inside a function, so the compiler names a gtts
// function by its full path. An IMPORT of a gtts module is the fault this guards against.
function gttsBinding(bytes, id, name) {
  const full = [id, name, `${id}::${name}`].join();
  let referenced = false;
  let imported = false;
  walkFrames(parseModule(bytes).root, (frame) => {
    for (const ins of frame.instructions) {
      const { syms, mods } = ins.operands;
      if (OPNAME[ins.op] === 'IMPORT' && mods.some((m) => m.startsWith('gtts:'))) imported = true;
      if (OPNAME[ins.op] === 'VARIABLE_EVAL' && syms.join() === full) referenced = true;
    }
  });
  return { referenced, imported };
}

function runExample(source, moduleId, double) {
  const js = ts.transpileModule(source, {
    compilerOptions: {
      module: ts.ModuleKind.CommonJS,
      target: ts.ScriptTarget.ES2020,
      removeComments: true,
    },
    reportDiagnostics: true,
  });
  if (js.diagnostics && js.diagnostics.length) {
    return { ok: false, message: 'transpile: ' + ts.flattenDiagnosticMessageText(js.diagnostics[0].messageText, ' ') };
  }
  const mod = { exports: {} };
  const req = (spec) => {
    if (spec === moduleId) return double.module;
    throw new Error('unexpected require in example: ' + spec);
  };
  try {
    // eslint-disable-next-line no-new-func
    const fn = new Function('exports', 'module', 'require', js.outputText);
    fn(mod.exports, mod, req);
  } catch (err) {
    return { ok: false, message: 'load: ' + (err && err.message ? err.message : String(err)) };
  }
  if (typeof mod.exports.run !== 'function') {
    return { ok: false, message: 'example does not export run()' };
  }
  let result;
  try {
    result = mod.exports.run();
  } catch (err) {
    return { ok: false, message: 'run threw: ' + (err && err.message ? err.message : String(err)) };
  }
  if (!result || result.ok !== true) {
    return {
      ok: false,
      message: result && result.ok === false
        ? `run failed: ${result.code}: ${result.message}`
        : 'run() did not return a result object',
    };
  }
  return { ok: true };
}

// gtts:data examples execute in the real gtts-vm build-time sandbox through
// gtmod build: the example's run() becomes the temp mod's data entry main().
function runDataExampleViaVm(source, fnName, outDir) {
  const modId = 'gtts-data-example-' + fnName.toLowerCase().replace(/[^a-z0-9_-]/g, '-');
  const modDir = join(outDir, 'data-vm-' + fnName);
  mkdirSync(join(modDir, 'scripts'), { recursive: true });
  writeFileSync(join(modDir, 'mod.toml'), [
    `id = "${modId}"`,
    `name = "${modId}"`,
    'version = "0.1.0"',
    'author = "gtts-lib tests"',
    'game = "UCES01245@2.00"',
    'api = "^1"',
    'data_entry = "scripts/data.ts"',
    '',
  ].join('\n'));
  const entry = source.replace(/export\s+function\s+run\s*\(/, 'export function main(');
  writeFileSync(join(modDir, 'scripts', 'data.ts'), entry);
  const r = spawnSync('cargo', [
    'run', '--quiet', '--manifest-path', resolve(repoRoot, 'rust', 'Cargo.toml'),
    '-p', 'gtmod', '--', 'build', modDir, '--json',
  ], { cwd: repoRoot, encoding: 'utf8' });
  let json = null;
  try { json = JSON.parse(r.stdout); } catch {}
  if (r.status !== 0 || !json || json.ok !== true) {
    const diag = json && json.diagnostics && json.diagnostics.length
      ? json.diagnostics.map((d) => `${d.code}: ${d.message}`).join('; ')
      : (r.stderr || r.stdout || ('exit ' + r.status));
    return { ok: false, message: 'gtmod build/gtts-vm: ' + diag.trim() };
  }
  if (!json.data || json.data.patchCount < 1) {
    return { ok: false, message: 'gtmod build/gtts-vm: example emitted no data patches' };
  }
  return { ok: true };
}

export function runExamples({ modules = null, log = console.log, error = console.error } = {}) {
  const manifest = loadManifest();
  const selected = modules && modules.length
    ? modules
    : manifest.modules.map((m) => m.id);
  let failures = 0;
  let total = 0;
  for (const id of selected) {
    const mod = findModule(manifest, id);
    if (!mod) {
      error(`FAIL: unknown module ${id}`);
      failures++;
      continue;
    }
    const outDir = mkdtempSync(join(tmpdir(), 'gtts-lib-'));
    let compiled = 0;
    let passed = 0;
    for (const fn of mod.functions) {
      total++;
      const path = exampleFile(manifest, mod, fn);
      const label = relative(repoRoot, path);
      const out = join(outDir, `${mod.key}_${fn.name}.adc`);
      const r = compileExample(path, out, mod.permissions || []);
      let json = null;
      try { json = JSON.parse(r.stdout); } catch {}
      if (r.status !== 0 || !json || json.ok !== true) {
        failures++;
        const diag = json && json.diagnostics && json.diagnostics.length
          ? json.diagnostics.map((d) => `${d.line}:${d.col} ${d.code} ${d.message}`).join('; ')
          : (r.stderr || r.stdout || 'exit ' + r.status);
        error(`FAIL: ${label}: compile: ${diag}`);
        continue;
      }
      compiled++;
      let bytes;
      try {
        bytes = new Uint8Array(readFileSync(out));
      } catch (err) {
        failures++;
        error(`FAIL: ${label}: missing output: ${err.message}`);
        continue;
      }
      const binding = gttsBinding(bytes, id, fn.name);
      if (!binding.referenced || binding.imported) {
        failures++;
        error(`FAIL: ${label}: compiled bytecode ${binding.imported ? 'imports a gtts module' : 'does not name'} ${id}::${fn.name}`);
        continue;
      }
      const src = readFileSync(path, 'utf8');
      if (id === 'gtts:data') {
        const result = runDataExampleViaVm(src, fn.name, outDir);
        if (!result.ok) {
          failures++;
          error(`FAIL: ${label}: ${result.message}`);
          continue;
        }
        passed++;
        continue;
      }
      const double = createModuleDouble(id);
      const result = runExample(src, id, double);
      if (!result.ok) {
        failures++;
        error(`FAIL: ${label}: ${result.message}`);
        continue;
      }
      if (!double.calls.some((c) => c.op === fn.name)) {
        failures++;
        error(`FAIL: ${label}: example did not call ${id}.${fn.name}`);
        continue;
      }
      passed++;
    }
    log(`module=${id} functions=${mod.functions.length} compiled=${compiled} ran=${passed} passed=${passed} failed=${mod.functions.length - passed}`);
  }
  log(`gtts lib examples modules=${selected.length} functions=${total} failures=${failures}`);
  return failures === 0;
}

function main() {
  const argv = process.argv.slice(2);
  const modules = [];
  for (let i = 0; i < argv.length; i++) {
    const arg = argv[i];
    if (arg === '--module') modules.push(argv[++i]);
    else if (arg === '-h' || arg === '--help') {
      console.log('usage: node tools/gtts/lib/tests/run.mjs [--module <gtts:module>]...');
      return;
    } else {
      console.error('unknown argument: ' + arg);
      process.exitCode = 2;
      return;
    }
  }
  if (!runExamples({ modules })) process.exitCode = 1;
}

if (resolve(process.argv[1] || '') === fileURLToPath(import.meta.url)) main();
