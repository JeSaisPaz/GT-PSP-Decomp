#!/usr/bin/env node
// Exact round-trip gate over all 71 shipped scripts.
//   (a) byte-identical with layout annotations (gtts decompile -> TS -> gtts build)
//   (b) instruction-stream equal with annotations stripped
// Layout-owned fields (frame metadata, lines, slot indices, symbol-chain
// encoding) are ignored for (b) and reported as documented layout differences.
import { existsSync, readFileSync, readdirSync, statSync, mkdtempSync, writeFileSync, rmSync } from 'node:fs';
import { join, dirname, resolve, relative } from 'node:path';
import { tmpdir } from 'node:os';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';
import { ts } from '../../compiler/subset.mjs';
import { lowerModule } from '../../compiler/lower.mjs';
import { emitAdc } from '../../compiler/emit.mjs';
import { parseModule } from '../../../adhoc/lib/adc.mjs';
import { OPCODES } from '../../../adhoc/lib/opcodes.mjs';
import {
  embedAnnotation,
  extractAnnotation,
  applyAnnotation,
} from '../../../adhoc/lib/annotations.mjs';
import { decompileIR } from '../decompile.mjs';
import { generateGameDeclarations } from '../game-declarations.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const repo = resolve(here, '..', '..', '..', '..');
const OPNAME = OPCODES.map((e) => e.name);
const NORMALIZE_OP = new Set([0x24, 0x26]);
const SYM_LIST_OPS = new Set([0x24, 0x26, 0x25, 0x03]);

function findAdc(dir, out = []) {
  for (const name of readdirSync(dir)) {
    const full = join(dir, name);
    if (statSync(full).isDirectory()) findAdc(full, out);
    else if (name.endsWith('.adc')) out.push(full);
  }
  return out;
}

function parseTs(text, name) {
  return ts.createSourceFile(name, text, ts.ScriptTarget.ES2020, true, ts.ScriptKind.TS);
}

function compileBody(text, name) {
  const sf = parseTs(text, name);
  const mode = text.includes('__exactLayout(') ? 'exact' : 'mod';
  return lowerModule(sf, name, name, { mode });
}

function operandText(ins, key, value) {
  if (SYM_LIST_OPS.has(ins.op) && key === 'syms') {
    const list = Array.isArray(value) ? value : [];
    return JSON.stringify(list.length ? list[list.length - 1] : value);
  }
  return JSON.stringify(value, (k, v) => (typeof v === 'bigint' ? String(v) : v));
}

function firstStreamDiff(a, b, path = 'root') {
  if (a.instructions.length !== b.instructions.length) {
    return path + ': instruction count ' + a.instructions.length + ' != ' + b.instructions.length;
  }
  for (let i = 0; i < a.instructions.length; i++) {
    const ia = a.instructions[i];
    const ib = b.instructions[i];
    if (ia.op !== ib.op) {
      return path + '[' + i + ']: op ' + (OPNAME[ia.op] || ia.op) + ' != ' + (OPNAME[ib.op] || ib.op);
    }
    const oa = ia.operands || {};
    const ob = ib.operands || {};
    const keys = new Set([...Object.keys(oa), ...Object.keys(ob)]);
    for (const k of keys) {
      if (NORMALIZE_OP.has(ia.op) && k === 'idx') continue;
      const sa = operandText(ia, k, oa[k]);
      const sb = operandText(ib, k, ob[k]);
      if (sa !== sb) {
        return path + '[' + i + ']: ' + (OPNAME[ia.op] || ia.op) + ' ' + k + ' ' + sa + ' != ' + sb;
      }
    }
    if (Boolean(ia.child) !== Boolean(ib.child)) {
      return path + '[' + i + ']: child presence mismatch';
    }
    if (ia.child) {
      const d = firstStreamDiff(ia.child, ib.child, path + '[' + i + '].child');
      if (d) return d;
    }
  }
  return null;
}

const files = findAdc(join(repo, 'extracted', 'vol')).sort();
const results = {
  total: files.length,
  byteIdentical: 0,
  streamEqual: 0,
  insnsTotal: 0,
  insnsNormal: 0,
  insnsIntrinsic: 0,
};
const byteDiffs = [];
const streamDiffs = [];
const tscDir = mkdtempSync(join(tmpdir(), 'gtts-gate-tsc-'));
const modules = [];
const tscFiles = [];

for (const input of files) {
  const rel = relative(repo, input);
  const origBytes = readFileSync(input);
  let origIr;
  try {
    origIr = parseModule(new Uint8Array(origBytes));
  } catch (err) {
    byteDiffs.push(rel + ': parse original failed: ' + err.message);
    streamDiffs.push(rel + ': parse original failed');
    continue;
  }
  let body;
  try {
    const stats = { total: 0, normal: 0, intrinsic: 0 };
    body = decompileIR(origIr, { stats });
    results.insnsTotal += stats.total;
    results.insnsNormal += stats.normal;
    results.insnsIntrinsic += stats.intrinsic;
  } catch (err) {
    byteDiffs.push(rel + ': gtts decompile failed: ' + err.message);
    streamDiffs.push(rel + ': gtts decompile failed: ' + err.message);
    continue;
  }
  modules.push(origIr);
  const tscPath = join(tscDir, 's' + tscFiles.length + '.ts');
  writeFileSync(tscPath, body);
  tscFiles.push(tscPath);
  const annotatedTs = embedAnnotation(body, origIr);
  const annotation = extractAnnotation(annotatedTs);
  try {
    const compiled = compileBody(annotation.body, input);
    const applied = applyAnnotation(compiled, annotation.payload);
    if (!applied.ok) {
      byteDiffs.push(rel + ': applyAnnotation failed: ' + applied.reason);
    } else {
      const out = emitAdc(compiled, {
        symbolOrder: annotation.payload.symbolOrder,
        versionText: annotation.payload.module && annotation.payload.module.versionText,
      });
      if (Buffer.compare(Buffer.from(out), origBytes) === 0) results.byteIdentical++;
      else byteDiffs.push(rel + ': bytes differ');
    }
  } catch (err) {
    byteDiffs.push(rel + ': gtts build annotated failed: ' + err.message);
  }
  try {
    const strippedTs = extractAnnotation(annotatedTs).body;
    const compiled = compileBody(strippedTs, input);
    const out = emitAdc(compiled);
    const rebuiltIr = parseModule(out);
    const diff = firstStreamDiff(origIr.root, rebuiltIr.root);
    if (diff === null) results.streamEqual++;
    else streamDiffs.push(rel + ': ' + diff);
  } catch (err) {
    streamDiffs.push(rel + ': gtts build stripped failed: ' + err.message);
  }
}

let tscDiagnostics = 0;
let tscOutput = '';
if (tscFiles.length > 0) {
  const gameDts = join(tscDir, 'game.d.ts');
  writeFileSync(gameDts, generateGameDeclarations(modules));
  const tscBin = resolve(repo, 'tools', 'adhoc', 'node_modules', 'typescript', 'bin', 'tsc');
  const args = [
    tscBin,
    '--noEmit',
    '--strict',
    '--skipLibCheck',
    '--target', 'ES2020',
    '--module', 'commonjs',
    '--lib', 'ES2020',
    resolve(repo, 'tools', 'adhoc', 'lib', 'builtins.d.ts'),
    gameDts,
    ...tscFiles,
  ];
  const result = spawnSync(process.execPath, args, {
    cwd: repo,
    encoding: 'utf8',
    maxBuffer: 64 * 1024 * 1024,
  });
  tscOutput = (result.stdout || '') + (result.stderr || '');
  tscDiagnostics = (tscOutput.match(/error TS\d+:/g) || []).length;
  if (result.status !== 0 && tscDiagnostics === 0) tscDiagnostics = 1;
}

console.log(
  'gate files=' + results.total +
  ' byteIdentical=' + results.byteIdentical + '/' + results.total +
  ' streamEqual=' + results.streamEqual + '/' + results.total,
);
console.log(
  'instructions total=' + results.insnsTotal +
  ' normal=' + results.insnsNormal +
  ' intrinsic=' + results.insnsIntrinsic +
  ' (' + ((100 * results.insnsIntrinsic) / results.insnsTotal).toFixed(1) + '%)',
);
console.log('gate tscStrict=' + (tscDiagnostics === 0 ? 'PASS' : 'FAIL') + ' files=' + tscFiles.length + ' diagnostics=' + tscDiagnostics);
for (const d of byteDiffs.slice(0, 20)) console.log('  byte ' + d);
for (const d of streamDiffs.slice(0, 20)) console.log('  stream ' + d);
if (tscDiagnostics !== 0 && tscOutput) {
  const lines = tscOutput.split(/\r?\n/).filter(Boolean).slice(0, 20);
  for (const line of lines) console.log('  tsc ' + line);
}
rmSync(tscDir, { recursive: true, force: true });
if (results.total !== 71 || results.byteIdentical !== 71 || results.streamEqual !== 71 || tscDiagnostics !== 0) process.exitCode = 1;
