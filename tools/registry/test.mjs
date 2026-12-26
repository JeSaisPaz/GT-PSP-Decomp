#!/usr/bin/env node
// B3 registry tests: 30,377 functions with valid signatures, symbols, 71 scripts,
// deterministic rebuild and committed output sync.
import { spawnSync } from 'node:child_process';
import { existsSync, mkdtempSync, readFileSync, readdirSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const repoRoot = resolve(here, '..', '..');
const builder = join(here, 'build_registry.mjs');
const registryDir = join(repoRoot, 'registry');
let checks = 0;
let failures = 0;
function check(cond, msg) {
  checks++;
  if (!cond) {
    failures++;
    console.error('FAIL: ' + msg);
  }
}
const TYPE_RE = /^(int|uint|long|ulong|float|double|void|nil|GuestPtr<[A-Za-z_][A-Za-z0-9_]*>)$/;

const tmp = mkdtempSync(join(tmpdir(), 'gt-registry-'));
const r1 = spawnSync(process.execPath, [builder, '--out', tmp, '--quiet'], { cwd: repoRoot, encoding: 'utf8' });
check(r1.status === 0, 'builder exits 0: ' + r1.stderr);
for (const name of ['functions.json', 'symbols.json', 'scripts.json']) {
  const committed = join(registryDir, name);
  check(existsSync(committed), 'committed registry file exists: ' + name);
  if (existsSync(committed)) {
    check(readFileSync(committed, 'utf8') === readFileSync(join(tmp, name), 'utf8'), 'deterministic rebuild matches committed ' + name);
  }
}

const functionsDoc = JSON.parse(readFileSync(join(registryDir, 'functions.json'), 'utf8'));
const functions = functionsDoc.entries;
check(functionsDoc.count === 30377 && functions.length === 30377, '30,377 function entries');
const seenAddr = new Set();
const seenName = new Set();
let prevAddr = -1;
let sorted = true;
let badSig = 0;
let badFields = 0;
for (const f of functions) {
  if (!/^0x[0-9a-f]{8}$/.test(f.addr || '')) badFields++;
  const n = parseInt(f.addr, 16);
  if (n < prevAddr) sorted = false;
  prevAddr = n;
  if (seenAddr.has(f.addr)) badFields++;
  seenAddr.add(f.addr);
  if (!f.name || seenName.has(f.name)) badFields++;
  seenName.add(f.name);
  if (!Array.isArray(f.aliases) || !f.source || typeof f.size !== 'number') badFields++;
  if (!f.signature || !TYPE_RE.test(f.signature.ret) || !Array.isArray(f.signature.args) || f.signature.args.some((t) => !TYPE_RE.test(t))) badSig++;
}
check(badFields === 0, 'unique addr/name and well-formed fields');
check(sorted, 'functions sorted by address');
check(badSig === 0, 'every function has a valid non-null signature');
check(seenAddr.size === 30377, '30,377 unique function addresses');

// 20 signature spot-checks against readable C / ghidra decomp files.
const spot = [
  ['0x00000028', 'void', []],
  ['0x0000010c', 'uint', ['uint', 'uint']],
  ['0x000004e4', 'uint', []],
  ['0x00037bd8', 'void', ['GuestPtr<void>', 'int', 'GuestPtr<void>']],
  ['0x0003c85c', 'void', ['GuestPtr<void>', 'int', 'GuestPtr<void>']],
  ['0x00039648', 'void', ['GuestPtr<void>', 'int', 'GuestPtr<void>']],
  ['0x000385bc', 'void', ['GuestPtr<void>', 'int', 'GuestPtr<void>']],
  ['0x0003a7cc', 'void', ['GuestPtr<void>', 'int', 'GuestPtr<void>']],
  ['0x00039db8', 'void', ['GuestPtr<void>', 'int', 'GuestPtr<void>']],
  ['0x00132748', 'GuestPtr<void>', ['GuestPtr<void>', 'ulong', 'GuestPtr<void>']],
  ['0x00133918', 'GuestPtr<void>', ['GuestPtr<void>', 'ulong', 'GuestPtr<void>']],
  ['0x0021907c', 'int', ['GuestPtr<void>', 'uint', 'GuestPtr<void>', 'GuestPtr<void>', 'GuestPtr<void>']],
  ['0x00218ecc', 'int', ['GuestPtr<void>', 'uint', 'GuestPtr<void>', 'GuestPtr<void>', 'GuestPtr<void>', 'uint']],
  ['0x00219398', 'int', ['GuestPtr<void>', 'uint', 'GuestPtr<void>', 'GuestPtr<void>']],
  ['0x00325e88', 'uint', ['uint', 'GuestPtr<void>', 'uint']],
  ['0x0023ff60', 'void', ['GuestPtr<void>', 'int', 'GuestPtr<void>']],
  ['0x000a1a90', 'int', ['GuestPtr<void>']],
  ['0x000a1804', 'uint', ['GuestPtr<void>']],
  ['0x000a22e4', 'void', ['GuestPtr<void>', 'uint']],
  ['0x00017324', 'GuestPtr<void>', ['GuestPtr<void>', 'GuestPtr<void>']],
];
const byAddr = new Map(functions.map((f) => [f.addr, f]));
let spotOk = 0;
for (const [addr, ret, args] of spot) {
  const f = byAddr.get(addr);
  const ok = f && f.signature && f.signature.ret === ret && JSON.stringify(f.signature.args) === JSON.stringify(args);
  if (ok) spotOk++;
  else console.error(`FAIL: spot ${addr}: got ${JSON.stringify(f && f.signature)} expected ${ret} ${JSON.stringify(args)}`);
}
check(spotOk === spot.length, `20 signature spot-checks (${spotOk}/${spot.length})`);

// Symbols.
const symbolsDoc = JSON.parse(readFileSync(join(registryDir, 'symbols.json'), 'utf8'));
const symbols = symbolsDoc.entries;
check(symbolsDoc.count > 10000 && symbols.length === symbolsDoc.count, 'guest symbols registry populated');
const symNames = new Set();
let symBad = 0;
let prevSym = -1;
let symSorted = true;
for (const s of symbols) {
  if (!s.name || symNames.has(s.name)) symBad++;
  symNames.add(s.name);
  if (!/^0x[0-9a-f]{8}$/.test(s.addr) || typeof s.type !== 'string' || typeof s.size !== 'number') symBad++;
  const n = parseInt(s.addr, 16);
  if (n < prevSym) symSorted = false;
  prevSym = n;
}
check(symBad === 0, 'symbols have unique names and valid addr/type/size');
check(symSorted, 'symbols sorted by address');
check(symbols.some((s) => s.type === 'GuestPtr<void>'), 'pointer symbol typing present');

// Scripts: all 71 .adc modules under extracted/vol covered.
const scriptsDoc = JSON.parse(readFileSync(join(registryDir, 'scripts.json'), 'utf8'));
const scripts = scriptsDoc.scripts;
check(Array.isArray(scripts) && scripts.length === 71, '71 script modules covered');
function walkAdc(dir, out = []) {
  if (!existsSync(dir)) return out;
  for (const e of readdirSync(dir, { withFileTypes: true })) {
    const p = join(dir, e.name);
    if (e.isDirectory()) walkAdc(p, out);
    else if (e.name.endsWith('.adc')) out.push(relative(join(repoRoot, 'extracted/vol'), p).replace(/\\/g, '/'));
  }
  return out;
}
const adcFiles = walkAdc(join(repoRoot, 'extracted/vol')).sort();
check(adcFiles.length === 71, 'extracted/vol contains 71 .adc modules');
const scriptPaths = scripts.map((s) => s.path);
check(JSON.stringify([...scriptPaths].sort()) === JSON.stringify(adcFiles), 'scripts.json covers every .adc module');
let scriptBad = 0;
const seenModules = new Set();
for (const s of scripts) {
  if (!s.module || !s.path || seenModules.has(s.module)) scriptBad++;
  seenModules.add(s.module);
  if (!Array.isArray(s.symbols) || !Array.isArray(s.classes) || !Array.isArray(s.methods) || !Array.isArray(s.functions) ||
      !Array.isArray(s.patch_targets) || s.patch_targets.length === 0) scriptBad++;
  if (s.error) scriptBad++;
}
check(scriptBad === 0, 'each script has module/logical names and patch targets');
const app = scripts.find((s) => s.path === 'scripts/gt5m/Application.adc');
check(app && app.functions.includes('main') && app.patch_targets.includes('scripts/gt5m/Application') &&
      app.patch_targets.includes('scripts/gt5m/Application::main') &&
      app.symbols.includes('bootstrap_module::execBoot'), 'Application.adc logical names/patch targets');

rmSync(tmp, { recursive: true, force: true });
if (failures) {
  console.error(`registry test: checks=${checks} failures=${failures}`);
  process.exit(1);
}
console.log(`registry test: functions=${functions.length} symbols=${symbols.length} scripts=${scripts.length} checks=${checks} failures=0`);
