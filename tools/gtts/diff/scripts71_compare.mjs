#!/usr/bin/env node
// G4 71-script direct-function differential: generate direct fixtures for every
// top-level function of the 71 game scripts, run gtts-vm, readable C and (when a
// recompiled-VM runner is available) the recompiled oracle, compare canonical
// traces, collect per-script CFG block coverage, and classify PASS/FAIL/INCONCLUSIVE.
import { mkdirSync, writeFileSync, readFileSync, existsSync } from 'node:fs';
import { join, dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { generateScriptFixtures, listScriptFiles } from './scripts71_fixtures.mjs';
import { runGttsFixture } from './engines/gtts.mjs';
import { runReadableFixture } from './engines/readable.mjs';
import { runRecompiledFixture } from './engines/recompiled.mjs';
import { compareTraces } from './compare.mjs';
import { readHarnessVersion, findRunner } from './engines/common.mjs';
import { reportScripts } from './coverage.mjs';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..');

function errorOf(trace) {
  if (!trace) return null;
  const evErr = trace.events?.find((e) => e.error)?.error || null;
  const resErr = trace.result?.error || null;
  const e = evErr || resErr;
  if (!e) return null;
  const code = e.code ?? null;
  const errorClass = e.errorClass ?? (code === 'EBOOT_ASSERT' ? 'eboot_assert_fault' : 'vm_error');
  return {
    code,
    message: e.message ?? null,
    errorClass,
    assert: e.assert ?? (code === 'EBOOT_ASSERT' ? e.message ?? null : null),
    pc: e.pc ?? null,
    line: e.line ?? null,
  };
}

function engineOk(trace) {
  return !!trace && trace.result?.ok === true;
}

// Note 23 invalid-context rule: when the recompiled original itself faults during
// a direct fixture (EBOOT release-assert stub then guest fault, or a raw guest
// memory fault), the context is invalid and must never be a three-way FAIL.
// These direct fixtures lack the game module-constructor/global builtin setup.
function referenceFaultError(trace) {
  const e = errorOf(trace);
  if (!e) return null;
  if (e.code === 'EBOOT_ASSERT') return e;
  if (e.code === 'VM_ERROR' && /guest (memory access|fault)|memory access outside/i.test(e.message || '')) return e;
  return null;
}

function classifyInconclusive(gErr, rErr) {
  const code = gErr?.code || rErr?.code || 'UNKNOWN';
  const msg = (gErr?.message || rErr?.message || '').trim();
  if (code === 'EBOOT_ASSERT') {
    return `EBOOT release assert-fault (${msg || 'assert'}): direct fixture lacks required module/global setup; real EBOOT assert stub is a no-op then guest faults (no successful result)`;
  }
  if (code === 'BAD_VARIABLE') return `missing game native/module path${msg ? `: ${msg}` : ''}`;
  if (code === 'NULL_OBJECT') return `nil object/argument${msg ? `: ${msg}` : ''}`;
  if (code === 'NULL_CALLEE') return `unresolved native callee${msg ? `: ${msg}` : ''}`;
  if (code === 'NATIVE_UNIMPLEMENTED') return `game native not provided${msg ? `: ${msg}` : ''}`;
  if (code === 'MODULE_NOT_FOUND') return `game module require missing${msg ? `: ${msg}` : ''}`;
  if (code === 'ENTRY_NOT_FOUND') return 'entry not found by readable loader';
  if (/unsupported opcode/i.test(msg)) return `readable unsupported opcode: ${msg}`;
  if (/assert:/i.test(msg)) return `readable/decompiled assert: ${msg}`;
  return `${code}${msg ? `: ${msg}` : ''}`;
}

export function runScripts71Compare({ offset = 0, limit = null, scriptFilter = null, outFile = join(repoRoot, 'work', 'gtts-diff', 'scripts71-compare.json'), quiet = false, useRecompiled = true } = {}) {
  const harnessVersion = readHarnessVersion();
  const allScripts = listScriptFiles();
  const allFixtures = generateScriptFixtures();
  let fixtures = allFixtures;
  if (scriptFilter) fixtures = fixtures.filter((f) => f.script === scriptFilter || f.script.includes(scriptFilter));
  const start = Math.max(0, offset | 0);
  if (start > 0) fixtures = fixtures.slice(start);
  if (limit != null && limit >= 0) fixtures = fixtures.slice(0, limit);
  const recRunner = useRecompiled ? findRunner('recompiled', null) : null;
  const recReason = recRunner ? null : 'recompiled_runner_not_found: no standalone recompiled adhoc runner (GT_RECOMPILED_RUNNER or build/runtime/gt_adhoc_recomp_run); gt_headless/gt_play have no direct fixture harness';
  const hitsDir = join(repoRoot, 'work', 'gtts-diff', 'scripts71-hits');
  mkdirSync(hitsDir, { recursive: true });
  const hitsByScript = {};
  const rows = [];
  const failures = [];
  let twoWayPass = 0, twoWayFail = 0, twoWayInconclusive = 0;
  let pass = 0, fail = 0, inconclusive = 0, unproven = 0, referenceFaults = 0;
  for (const f of fixtures) {
    const hitsFile = join(hitsDir, `${f.fixture.name}.hits.json`);
    try { if (existsSync(hitsFile)) readFileSync(hitsFile); } catch {}
    const g = runGttsFixture(f.fixtureFile, { extraArgs: ['--hits-out', hitsFile] });
    const r = runReadableFixture(f.fixtureFile);
    const rec = recRunner ? runRecompiledFixture(f.fixtureFile, { runner: recRunner }) : { available: false, reason: recReason, trace: null };
    if (existsSync(hitsFile)) {
      try {
        const parsed = JSON.parse(readFileSync(hitsFile, 'utf8'));
        const list = hitsByScript[f.script] || (hitsByScript[f.script] = []);
        for (const pc of parsed.pcs || []) list.push({ frame: f.coverageFrame, pc });
      } catch {}
    }
    const gErr = errorOf(g.trace);
    const rErr = errorOf(r.trace);
    const recErr = errorOf(rec.trace);
    let twoWayVerdict, reason = null, clauses = [], mismatchCount = 0;
    if (!g.available || !r.available) {
      twoWayVerdict = 'INCONCLUSIVE';
      reason = !g.available ? 'gtts runner unavailable' : 'readable runner unavailable';
      twoWayInconclusive++;
    } else {
      const cmp = compareTraces(g.trace, r.trace);
      clauses = cmp.clauses;
      mismatchCount = cmp.mismatchCount;
      if (cmp.verdict !== 'PASS') {
        twoWayVerdict = 'FAIL';
        twoWayFail++;
      } else if (engineOk(g.trace) && engineOk(r.trace)) {
        twoWayVerdict = 'PASS';
        twoWayPass++;
      } else {
        twoWayVerdict = 'INCONCLUSIVE';
        reason = classifyInconclusive(gErr, rErr);
        twoWayInconclusive++;
      }
    }
    let threeWay = twoWayVerdict;
    let threeWayReason = reason;
    let threeWayClauses = clauses;
    if (twoWayVerdict === 'FAIL') {
      threeWay = 'FAIL';
      failures.push({
        script: f.script, function: f.fixture.entry.name, frame: f.fixture.entry.frame,
        clauses, mismatchCount, mismatches: ClausesPreview(g, r, null),
        gtts: { ok: engineOk(g.trace), error: gErr },
        readable: { ok: engineOk(r.trace), error: rErr },
        recompiled: { available: rec.available, ok: engineOk(rec.trace), error: recErr },
      });
    } else if (!recRunner || !rec.available || !rec.trace) {
      threeWay = 'UNPROVEN_RECOMPILED_UNAVAILABLE';
      threeWayReason = rec.reason || recReason || 'recompiled oracle unavailable';
      unproven++;
    } else {
      const cG = compareTraces(g.trace, rec.trace);
      const cR = compareTraces(r.trace, rec.trace);
      if (cG.verdict !== 'PASS' || cR.verdict !== 'PASS') {
        const recFault = referenceFaultError(rec.trace);
        if (recFault) {
          threeWay = 'INCONCLUSIVE';
          threeWayClauses = [...new Set([...cG.clauses, ...cR.clauses])];
          threeWayReason = `reference_invalid: original EBOOT fault in direct fixture context (missing module/global/builtin initialization): ${recFault.code} ${recFault.message}@${recFault.pc}/${recFault.line}`;
          referenceFaults++;
        } else {
          threeWay = 'FAIL';
          threeWayClauses = [...new Set([...cG.clauses, ...cR.clauses])];
          const mismatchCount3 = cG.mismatchCount + cR.mismatchCount;
          fail++;
          failures.push({
            script: f.script, function: f.fixture.entry.name, frame: f.fixture.entry.frame,
            clauses: threeWayClauses, mismatchCount: mismatchCount3,
            mismatches: [...cG.mismatches, ...cR.mismatches].slice(0, 8),
            gtts: { ok: engineOk(g.trace), error: gErr },
            readable: { ok: engineOk(r.trace), error: rErr },
            recompiled: { available: true, ok: engineOk(rec.trace), error: recErr },
          });
        }
      } else if (twoWayVerdict === 'PASS' && engineOk(rec.trace)) {
        threeWay = 'PASS';
        pass++;
      } else {
        threeWay = 'INCONCLUSIVE';
        threeWayReason = classifyInconclusive(gErr, recErr);
      }
    }
    if (threeWay === 'INCONCLUSIVE') inconclusive++;
    if (twoWayVerdict === 'FAIL' && threeWay !== 'FAIL') { /* not possible */ }
    if (twoWayVerdict === 'FAIL') fail++;
    rows.push({
      script: f.script,
      frame: f.fixture.entry.frame,
      function: f.fixture.entry.name,
      args: f.fixture.args,
      verdict: threeWay,
      threeWay,
      twoWayVerdict,
      reason: threeWayReason,
      clauses: threeWayClauses,
      mismatchCount,
      gtts: { ok: engineOk(g.trace), state: g.trace?.result?.ok ? 'done' : 'error', error: gErr, result: g.trace?.result?.value ?? null },
      readable: { ok: engineOk(r.trace), state: r.trace?.result?.ok ? 'done' : 'error', error: rErr, result: r.trace?.result?.value ?? null },
      recompiled: { available: rec.available, ok: engineOk(rec.trace), error: recErr, reason: rec.reason ?? recReason, result: rec.trace?.result?.value ?? null },
    });
    if (!quiet && rows.length % 50 === 0) process.stderr.write(`[scripts71-compare] ${rows.length}/${fixtures.length}\n`);
  }
  function ClausesPreview(g, r, rec) {
    const out = [];
    if (g.trace && r.trace) {
      const c = compareTraces(g.trace, r.trace);
      out.push(...c.mismatches.slice(0, 5));
    }
    if (rec && rec.trace && g.trace) out.push(...compareTraces(g.trace, rec.trace).mismatches.slice(0, 5));
    return out;
  }
  try {
    writeFileSync(join(repoRoot, 'work', 'gtts-diff', 'scripts71-hits.json'), JSON.stringify(hitsByScript) + '\n');
  } catch {}
  const covReport = reportScripts({ hitsByScript });
  const covByPath = new Map(covReport.scripts.map((s) => [s.path, s]));
  const scriptMap = new Map();
  for (const file of allScripts) {
    const rel = file.slice(file.indexOf('extracted/vol/') + 'extracted/vol/'.length).replaceAll('\\', '/');
    const c = covByPath.get(rel) || {};
    scriptMap.set(rel, { script: rel, functions: 0, pass: 0, fail: 0, inconclusive: 0, unproven: 0, twoWayPass: 0, twoWayFail: 0, reasons: {}, blocks: c.blocks ?? 0, blocksCovered: c.blocksCovered ?? 0, blocksByFrame: c.blocksByFrame ?? [], coveragePercent: c.coveragePercent ?? 0, meetsBar: c.meetsBar ?? false, requiredPercent: c.requiredPercent ?? 90 });
  }
  for (const row of rows) {
    let s = scriptMap.get(row.script);
    if (!s) { const c = covByPath.get(row.script) || {}; s = { script: row.script, functions: 0, pass: 0, fail: 0, inconclusive: 0, unproven: 0, twoWayPass: 0, twoWayFail: 0, reasons: {}, blocks: c.blocks ?? 0, blocksCovered: c.blocksCovered ?? 0, coveragePercent: c.coveragePercent ?? 0, meetsBar: c.meetsBar ?? false }; scriptMap.set(row.script, s); }
    s.functions++;
    if (row.threeWay === 'PASS') s.pass++;
    else if (row.threeWay === 'FAIL') s.fail++;
    else if (row.threeWay === 'UNPROVEN_RECOMPILED_UNAVAILABLE') s.unproven++;
    else { s.inconclusive++; s.reasons[row.reason] = (s.reasons[row.reason] || 0) + 1; }
    if (row.twoWayVerdict === 'PASS') s.twoWayPass++;
    else if (row.twoWayVerdict === 'FAIL') s.twoWayFail++;
  }
  const scripts = [...scriptMap.values()].sort((a, b) => a.script.localeCompare(b.script));
  const result = {
    suite: 'scripts71-compare',
    harnessVersion,
    batch: { offset: start, limit: limit ?? null, totalFixtures: allFixtures.length },
    engines: {
      gtts: { label: 'adhoc_vm:gtts', available: true },
      readable: { label: 'adhoc_vm:readable', available: true },
      recompiled: { label: 'adhoc_vm:recompiled', available: !!recRunner, runner: recRunner, reason: recReason },
    },
    totalScripts: scripts.length,
    scriptsWithTopLevelFunctions: scripts.filter((s) => s.functions > 0).length,
    fixtures: fixtures.length,
    twoWay: { pass: twoWayPass, fail: twoWayFail, inconclusive: twoWayInconclusive },
    threeWay: { pass, fail, inconclusive, unprovenRecompiledUnavailable: unproven, referenceFaults },
    pass, fail, inconclusive, unproven,
    coverage: { ...covReport.summary, scriptsMeetingBar: covReport.summary.scriptsMeetingBar },
    scripts,
    rows,
  };
  mkdirSync(dirname(outFile), { recursive: true });
  writeFileSync(outFile, JSON.stringify(result, null, 2) + '\n');
  if (!quiet) {
    for (const s of scripts) {
      if (s.functions === 0 && s.blocks === 0) continue;
      console.log(`${s.script}\tfunctions=${s.functions}\tPASS=${s.pass}\tFAIL=${s.fail}\tINCONCLUSIVE=${s.inconclusive}\tUNPROVEN_REC=${s.unproven}\tblocks=${s.blocksCovered}/${s.blocks}\tcoverage=${s.coveragePercent}%`);
    }
    console.log(`summary scripts=${result.totalScripts} withFunctions=${result.scriptsWithTopLevelFunctions} fixtures=${result.fixtures} twoWay(P/C/I)=${twoWayPass}/${twoWayFail}/${twoWayInconclusive} threeWay(P/F/I/invalidRef=${referenceFaults}/unprovenRec=${unproven})=${pass}/${fail}/${inconclusive} coverageBlocks=${covReport.summary.blocksCovered}/${covReport.summary.blocks} scriptsMeetingBar=${covReport.summary.scriptsMeetingBar}/71 recompiled=${!!recRunner}`);
  }
  return result;
}

function main(argv) {
  let limit = null, offset = 0, script = null, json = false, out = join(repoRoot, 'work', 'gtts-diff', 'scripts71-compare.json');
  let useRecompiled = true;
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--limit') limit = Number(argv[++i]);
    else if (a === '--offset') offset = Number(argv[++i]);
    else if (a === '--script') script = argv[++i];
    else if (a === '--out') out = resolve(argv[++i]);
    else if (a === '--json') json = true;
    else if (a === '--no-recompiled') useRecompiled = false;
    else if (a === '-h' || a === '--help') {
      console.log('usage: node tools/gtts/diff/scripts71_compare.mjs [--offset N] [--limit N] [--script <path-substr>] [--out <file>] [--json] [--no-recompiled]');
      return 0;
    } else throw new Error(`unexpected arg ${a}`);
  }
  const result = runScripts71Compare({ offset, limit, scriptFilter: script, outFile: out, quiet: json, useRecompiled });
  if (json) process.stdout.write(JSON.stringify(result, null, 2) + '\n');
  return 0;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try { process.exitCode = main(process.argv.slice(2)); }
  catch (err) { console.error(err.stack || String(err)); process.exitCode = 2; }
}
