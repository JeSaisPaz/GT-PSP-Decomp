#!/usr/bin/env node
// Native-module resolution contract canary for the runtime dispatch / gtts-vm
// bridge agreed with GttsVm1:
//   * EBOOT REQUIRE/global native modules (pdistd, pdiext, ...) are resolved from
//     the EBOOT root/system HModule scope and exposed as Rust native/scope objects
//     (not as VFS .adc loads).
//   * Startup scripts (bootstrap.initModules, GetDisplayVersionString) and the
//     Application root frame run without gtts-vm MODULE_NOT_FOUND/BAD_VARIABLE for
//     those native names, and match the readable/recompiled traces when valid.
// Run this probe once GttsVm1 lands native-module resolution:
//   node tools/gtts/diff/native_contract_probe.mjs [--json] [--expect-ready] [--record-manifest]
import { readFileSync, writeFileSync, mkdirSync, existsSync } from 'node:fs';
import { join, dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { runGttsFixture } from './engines/gtts.mjs';
import { runReadableFixture } from './engines/readable.mjs';
import { runRecompiledFixture } from './engines/recompiled.mjs';
import { compareTraces } from './compare.mjs';
import { readHarnessVersion, findRunner } from './engines/common.mjs';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..');
const FIXTURE_DIR = join(repoRoot, 'tests', 'gtts', 'diff', 'fixtures', 'direct');
const OUT_FILE = join(repoRoot, 'work', 'gtts-diff', 'native-contract.json');

export const CONTRACT_FIXTURES = [
  {
    file: join(FIXTURE_DIR, 'native_contract_bootstrap_initModules.json'),
    target: 'bootstrap.initModules REQUIRE pdistd/pdiext/menu/gtmenu/gtengine/pdiapp',
    nativeNames: ['pdistd', 'pdiext', 'menu', 'gtmenu', 'gtengine', 'pdiapp'],
  },
  {
    file: join(FIXTURE_DIR, 'native_contract_bootstrap_GetDisplayVersionString.json'),
    target: 'bootstrap.GetDisplayVersionString main::pdiext::MProductInformation',
    nativeNames: ['main::pdiext::MProductInformation::GetPDIVersion', 'main::pdiext::MProductInformation::GetProductVersion'],
  },
  {
    file: join(FIXTURE_DIR, 'native_contract_Application_root.json'),
    target: 'Application root module bootstrap load/exec (root frame contract)',
    nativeNames: ['bootstrap_module', 'bootstrap_module::execBoot'],
  },
];

function errorOf(trace) {
  if (!trace) return null;
  const e = trace.events?.find((ev) => ev.error)?.error || trace.result?.error || null;
  if (!e) return null;
  return { code: e.code ?? null, message: e.message ?? null, pc: e.pc ?? null, line: e.line ?? null };
}

function hasUnresolvedNative(err, names) {
  if (!err) return false;
  if (['MODULE_NOT_FOUND', 'BAD_VARIABLE', 'NULL_CALLEE', 'NATIVE_UNIMPLEMENTED', 'UNKNOWN_METHOD', 'EBOOT_ASSERT'].includes(err.code)) return true;
  const msg = String(err.message || '');
  if (/can't open module|module not found|bad variable|cannot resolve|unknown builtin method|cannot resolve/i.test(msg)) return true;
  return names.some((n) => msg.includes(n));
}

export function runNativeContractProbe({ recompiledRunner = process.env.GT_RECOMPILED_RUNNER || join(repoRoot, 'work', 'gtts-diff', 'gt_headless_oracle_stable') } = {}) {
  const harnessVersion = readHarnessVersion();
  const recRunner = findRunner('recompiled', recompiledRunner);
  const rows = [];
  for (const spec of CONTRACT_FIXTURES) {
    if (!existsSync(spec.file)) {
      rows.push({ target: spec.target, fixture: spec.file, missing: true });
      continue;
    }
    const g = runGttsFixture(spec.file, { traceOut: join(repoRoot, 'work', 'gtts-diff', 'traces', `contract_${spec.target.replace(/[^A-Za-z0-9_.-]/g, '_')}.gtts.trace.json`) });
    const r = runReadableFixture(spec.file);
    const rec = recRunner ? runRecompiledFixture(spec.file, { runner: recRunner }) : { available: false, reason: 'recompiled runner not found', trace: null };
    const gErr = errorOf(g.trace), rErr = errorOf(r.trace), recErr = errorOf(rec.trace);
    const gUnresolved = hasUnresolvedNative(gErr, spec.nativeNames);
    const rUnresolved = hasUnresolvedNative(rErr, spec.nativeNames);
    const cmpGR = g.trace && r.trace ? compareTraces(g.trace, r.trace) : null;
    const cmpGRec = g.trace && rec.trace ? compareTraces(g.trace, rec.trace) : null;
    const cmpRRec = r.trace && rec.trace ? compareTraces(r.trace, rec.trace) : null;
    let status = 'UNKNOWN';
    if (gUnresolved) status = 'NATIVE_UNRESOLVED';
    else if (cmpGR && cmpGR.verdict === 'PASS' && cmpGRec && cmpGRec.verdict === 'PASS' && cmpRRec && cmpRRec.verdict === 'PASS') {
      status = g.trace?.result?.ok && r.trace?.result?.ok && rec.trace?.result?.ok ? 'PASS' : 'INCONCLUSIVE_COMMON_FAILURE';
    } else if (cmpGRec && cmpGRec.verdict !== 'PASS' && rec.trace?.result?.ok) status = 'FAIL_GTT_VS_RECOMPILED';
    else status = 'INCONCLUSIVE';
    rows.push({
      target: spec.target,
      fixture: spec.file,
      nativeNames: spec.nativeNames,
      status,
      gttsNativeUnresolved: gUnresolved,
      readableNativeUnresolved: rUnresolved,
      gtts: { available: g.available, ok: g.trace?.result?.ok ?? null, error: gErr, unresolvedNative: gUnresolved },
      readable: { available: r.available, ok: r.trace?.result?.ok ?? null, error: rErr, unresolvedNative: rUnresolved },
      recompiled: { available: rec.available, ok: rec.trace?.result?.ok ?? null, error: recErr, reason: rec.reason ?? null },
      compare: { gttsReadable: cmpGR && { verdict: cmpGR.verdict, clauses: cmpGR.clauses }, gttsRecompiled: cmpGRec && { verdict: cmpGRec.verdict, clauses: cmpGRec.clauses }, readableRecompiled: cmpRRec && { verdict: cmpRRec.verdict, clauses: cmpRRec.clauses } },
    });
  }
  const contractReady = !rows.some((r) => r.gttsNativeUnresolved);
  const report = {
    suite: 'native-module-contract',
    harnessVersion,
    recompiledRunner: recRunner,
    contractReady,
    status: !contractReady ? 'NATIVE_UNRESOLVED' : rows.some((r) => r.status === 'FAIL_GTT_VS_RECOMPILED') ? 'FAIL' : rows.every((r) => r.status === 'PASS') ? 'PASS' : 'INCONCLUSIVE',
    rows,
  };
  mkdirSync(dirname(OUT_FILE), { recursive: true });
  writeFileSync(OUT_FILE, JSON.stringify(report, null, 2) + '\n');
  return report;
}

function main(argv) {
  let json = false, expectReady = false;
  for (const a of argv) {
    if (a === '--json') json = true;
    else if (a === '--expect-ready') expectReady = true;
    else if (a === '-h' || a === '--help') {
      console.log('usage: node tools/gtts/diff/native_contract_probe.mjs [--json] [--expect-ready]');
      return 0;
    } else throw new Error(`unexpected arg ${a}`);
  }
  const report = runNativeContractProbe();
  if (json) process.stdout.write(JSON.stringify(report, null, 2) + '\n');
  else {
    for (const r of report.rows) {
      console.log(`${r.target}\tstatus=${r.status}\tgtts=${r.gtts ? `${r.gtts.ok ? 'ok' : 'error'}:${r.gtts.error?.code || ''}:${r.gtts.error?.message || ''}` : 'missing'}\treadable=${r.readable ? `${r.readable.ok ? 'ok' : 'error'}:${r.readable.error?.code || ''}:${r.readable.error?.message || ''}` : 'missing'}\trecompiled=${r.recompiled ? `${r.recompiled.ok ? 'ok' : 'error'}:${r.recompiled.error?.code || ''}:${r.recompiled.error?.message || ''}` : 'missing'}`);
    }
    console.log(`summary status=${report.status} rows=${report.rows.length}`);
  }
  if (expectReady && !report.contractReady) return 1;
  return 0;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try { process.exitCode = main(process.argv.slice(2)); }
  catch (err) { console.error(err.stack || String(err)); process.exitCode = 2; }
}
