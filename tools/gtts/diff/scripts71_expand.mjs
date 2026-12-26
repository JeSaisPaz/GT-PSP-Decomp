#!/usr/bin/env node
// G4 direct-fixture corpus expansion beyond the baseline top-level FUNCTION_DEFINE
// fixtures (scripts71_fixtures.mjs):
//   root       - module root/init frame of every shipped script (entry.name "")
//   method     - first root-level METHOD_DEFINE for each distinct method name per module
//   func-typed - top-level FUNCTION_DEFINE entries with params, given made-up typed
//                primitive args (int/bool; the three engines all support these)
// Runs the three engines (gtts-vm, readable C, recompiled oracle), keeps every
// three-way PASS in the committed extra-fixture manifest, and reports new coverage.
import { mkdirSync, writeFileSync, readFileSync, existsSync } from 'node:fs';
import { join, dirname, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseModule } from '../../adhoc/lib/adc.mjs';
import { OPCODES } from '../../adhoc/lib/opcodes.mjs';
import { listScriptFiles } from './scripts71_fixtures.mjs';
import { runGttsFixture } from './engines/gtts.mjs';
import { runReadableFixture } from './engines/readable.mjs';
import { runRecompiledFixture } from './engines/recompiled.mjs';
import { compareTraces } from './compare.mjs';
import { readHarnessVersion, findRunner } from './engines/common.mjs';
import { findScripts, analyzeScript, reportScripts } from './coverage.mjs';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..');
export const EXTRA_MANIFEST = join(here, 'scripts71_extra_fixtures.json');

const OPNAME = OPCODES.map((e) => e.name);

const BOOL_NAME = /^(is_|has_|can_|no_|b$|flag|flg|cancelable|equalized|reverse|warp|enabled?|disabled?|visible|show|active|pause|running|done|complete|success|aborted|canceling|selected|opened?|closed?|.*_flg$|.*_flag$|.*_done$|.*_on$)/i;
const ZERO_NAME = /^(i|n|index|idx|pos|column|row|current|page|step|frame|offset|slot|no|num|count)$/i;
const SAFE_RE = /[^A-Za-z0-9_.-]/g;

function hex32(v) {
  return '0x' + (v >>> 0).toString(16).padStart(8, '0');
}

export function makeTypedArgs(params, variant = 'a') {
  return (params || []).map((p, i) => {
    const name = String(p?.name ?? '');
    const l = name.toLowerCase();
    if (BOOL_NAME.test(l)) {
      return { t: 'bool', v: variant === 'b' ? false : true };
    }
    if (ZERO_NAME.test(l)) {
      return { t: 'num', kind: 'int', bits: hex32(variant === 'b' ? 2 : 0) };
    }
    if (/^root$/i.test(l)) {
      // Adhoc class constructors carry an explicit ROOT parameter; make it a
      // non-nil primitive so missing-object checks do not always abort first.
      return variant === 'b' ? { t: 'bool', v: true } : { t: 'num', kind: 'int', bits: hex32(1) };
    }
    return { t: 'num', kind: 'int', bits: hex32(variant === 'b' ? 0 : 1) };
  });
}

function safePart(s) {
  return String(s).replace(SAFE_RE, '_');
}

function fixtureOf({ name, rel, entry, args }) {
  return {
    fixtureFormat: 'gtts-fixture-v1',
    name,
    kind: 'direct',
    module: `extracted/vol/${rel}`,
    entry,
    args,
    natives: [],
    setup: { objects: {}, roots: {}, moduleScope: true },
    trace: { mode: 'boundary' },
  };
}

// Enumerate expansion candidates from the 71 parsed modules. Order: roots, then
// methods and typed functions in script/instruction order.
export function generateExpansionCandidates({
  baseDir = join(repoRoot, 'extracted', 'vol'),
  outDir = join(repoRoot, 'work', 'gtts-diff', 'expanded-fixtures'),
  kinds = ['root', 'method', 'func-typed'],
  scriptFilter = null,
  variant = 'a',
} = {}) {
  mkdirSync(outDir, { recursive: true });
  const want = new Set(kinds);
  const scripts = listScriptFiles(baseDir);
  const fixtures = [];
  const write = (fixture, meta) => {
    const fixtureFile = join(outDir, `${fixture.name}.json`);
    writeFileSync(fixtureFile, JSON.stringify(fixture, null, 2) + '\n');
    fixtures.push({ fixture, fixtureFile, ...meta });
  };
  if (want.has('root')) {
    for (const file of scripts) {
      const rel = relative(baseDir, file).replaceAll('\\', '/');
      if (scriptFilter && !rel.includes(scriptFilter)) continue;
      const safe = safePart(rel.replace(/\.adc$/, ''));
      const fixture = fixtureOf({
        name: `s71x_root_${safe}`,
        rel,
        entry: { frame: 'root', name: '' },
        args: [],
      });
      write(fixture, { script: rel, frame: 'root', coverageFrame: 'root', moduleAbs: file, kind: 'root' });
    }
  }
  for (const file of scripts) {
    const rel = relative(baseDir, file).replaceAll('\\', '/');
    if (scriptFilter && !rel.includes(scriptFilter)) continue;
    const ir = parseModule(new Uint8Array(readFileSync(file)));
    const safeScript = safePart(rel.replace(/\.adc$/, ''));
    const seenNames = new Set();
    ir.root.instructions.forEach((ins, idx) => {
      const print = OPNAME[ins.op];
      if (ins.op !== 0x0a && ins.op !== 0x14) return;
      const name = ins.operands?.name;
      if (typeof name !== 'string' || !name || !ins.child) return;
      // All three entry lookups choose the first root instruction with this name;
      // only the first occurrence is addressable through entry.name.
      if (seenNames.has(name)) return;
      seenNames.add(name);
      const safeName = safePart(name);
      const params = ins.child.params || [];
      if (ins.op === 0x14 && want.has('method')) {
        const fixture = fixtureOf({
          name: `s71x_method_${safeScript}_${idx}_${safeName}_${variant}`,
          rel,
          entry: { frame: `root/${idx}:${print}`, name },
          args: makeTypedArgs(params, variant),
        });
        write(fixture, { script: rel, frame: `root/${idx}:${print}`, coverageFrame: `${idx}:${print}`, moduleAbs: file, kind: 'method' });
      } else if (ins.op === 0x0a && want.has('func-typed') && params.length > 0) {
        const fixture = fixtureOf({
          name: `s71x_ftyped_${safeScript}_${idx}_${safeName}_${variant}`,
          rel,
          entry: { frame: `root/${idx}:${print}`, name },
          args: makeTypedArgs(params, variant),
        });
        write(fixture, { script: rel, frame: `root/${idx}:${print}`, coverageFrame: `${idx}:${print}`, moduleAbs: file, kind: 'func-typed' });
      }
    });
  }
  return fixtures;
}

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

function referenceFaultError(trace) {
  const e = errorOf(trace);
  if (!e) return null;
  if (e.code === 'EBOOT_ASSERT') return e;
  if (e.code === 'VM_ERROR' && /guest (memory access|fault)|memory access outside/i.test(e.message || '')) return e;
  return null;
}

function isReadableUnsupported(trace) {
  const e = errorOf(trace);
  return !!e && /unsupported opcode/i.test(e.message || '');
}

function classifyInconclusive(gErr, rErr) {
  const code = gErr?.code || rErr?.code || 'UNKNOWN';
  const msg = (gErr?.message || rErr?.message || '').trim();
  if (code === 'EBOOT_ASSERT') return `EBOOT release assert-fault (${msg || 'assert'}): direct fixture lacks required module/global setup`;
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

function classifyRow(f, g, r, rec, recRunner) {
  const gErr = errorOf(g.trace);
  const rErr = errorOf(r.trace);
  const recErr = errorOf(rec.trace);
  const row = {
    kind: f.kind,
    script: f.script,
    frame: f.frame,
    coverageFrame: f.coverageFrame,
    function: f.fixture.entry.name,
    args: f.fixture.args,
    verdict: 'INCONCLUSIVE',
    reason: null,
    clauses: [],
    mismatchCount: 0,
    gtts: { ok: engineOk(g.trace), error: gErr, runnerReason: g.reason ?? null },
    readable: { ok: engineOk(r.trace), error: rErr, runnerReason: r.reason ?? null },
    recompiled: { ok: engineOk(rec.trace), error: recErr, available: rec.available, runnerReason: rec.reason ?? null },
  };
  if (!g.available || !r.available) {
    row.reason = !g.available ? 'gtts runner unavailable' : 'readable runner unavailable';
    return row;
  }
  row.readableCrash = !r.trace && !!r.reason && /SIGSEGV|signal|exit/i.test(r.reason);
  row.gttsCrash = !g.trace && !!g.reason && /SIGSEGV|signal|exit/i.test(g.reason);
  if (!recRunner || !rec.available || !rec.trace) {
    row.verdict = 'UNPROVEN_RECOMPILED_UNAVAILABLE';
    row.reason = rec.reason || 'recompiled runner unavailable';
    return row;
  }
  const recFault = referenceFaultError(rec.trace);
  if (recFault) {
    // Note 23 invalid-context rule: the recompiled original faulted in a direct
    // fixture lacking context, so this is never a three-way FAIL. Keep runner
    // crashes visible on the row (they are still reported in the crash summary).
    row.verdict = 'INCONCLUSIVE';
    row.reason = `reference_invalid: original EBOOT fault in direct fixture context: ${recFault.code} ${recFault.message}@${recFault.pc}/${recFault.line}` + (row.readableCrash ? `; readable runner crash: ${r.reason}` : '') + (row.gttsCrash ? `; gtts runner crash: ${g.reason}` : '');
    row.referenceInvalid = true;
    return row;
  }
  if (!g.trace || !r.trace) {
    const which = !g.trace ? `gtts (${g.reason || g.error || 'no trace'})` : `readable (${r.reason || r.error || 'no trace'})`;
    row.verdict = 'FAIL';
    row.reason = `runner produced no trace: ${which}`;
    return row;
  }
  const cmpGR = compareTraces(g.trace, r.trace);
  const cmpGRec = rec.available && rec.trace ? compareTraces(g.trace, rec.trace) : null;
  const cmpRRec = rec.available && rec.trace ? compareTraces(r.trace, rec.trace) : null;
  row.mismatchCount = cmpGR.mismatchCount + (cmpGRec?.mismatchCount || 0) + (cmpRRec?.mismatchCount || 0);
  row.clauses = [...new Set([...cmpGR.clauses, ...(cmpGRec?.clauses || []), ...(cmpRRec?.clauses || [])])];
  row.mismatches = [...cmpGR.mismatches, ...(cmpGRec?.mismatches || []), ...(cmpRRec?.mismatches || [])].slice(0, 8);
  const allOk = engineOk(g.trace) && engineOk(r.trace) && engineOk(rec.trace);
  const allEqual = cmpGR.verdict === 'PASS' && cmpGRec.verdict === 'PASS' && cmpRRec.verdict === 'PASS';
  if (allOk && allEqual) {
    row.verdict = 'PASS';
    return row;
  }
  if (isReadableUnsupported(r.trace) && cmpGRec && cmpGRec.verdict !== 'PASS') {
    // Reducible engine gap, but gtts vs recompiled disagreement is still a real
    // differential finding and reported as FAIL.
    row.verdict = 'FAIL';
    row.reason = 'gtts-vs-recompiled mismatch (readable: unsupported opcode)';
    return row;
  }
  if (isReadableUnsupported(r.trace)) {
    row.verdict = 'INCONCLUSIVE';
    row.reason = classifyInconclusive(gErr, rErr);
    return row;
  }
  const hardMismatch = cmpGR.verdict !== 'PASS' || (cmpGRec && cmpGRec.verdict !== 'PASS') || (cmpRRec && cmpRRec.verdict !== 'PASS');
  if (hardMismatch) {
    row.verdict = 'FAIL';
    row.reason = `canonical mismatch: clauses=${row.clauses.join(',')}`;
    return row;
  }
  // Traces equal but at least one engine reports an error: inconclusive because the
  // direct fixture inputs lacked context (same error in all three engines).
  row.verdict = 'INCONCLUSIVE';
  row.reason = classifyInconclusive(gErr, rErr);
  return row;
}

function readHits(file) {
  if (!existsSync(file)) return [];
  try {
    const p = JSON.parse(readFileSync(file, 'utf8'));
    return Array.isArray(p.pcs) ? p.pcs : [];
  } catch {
    return [];
  }
}

function mergeManifest(path, newFixtureRows) {
  let data = { schemaVersion: 1, description: 'Direct fixtures added by scripts71_expand.mjs after three-engine PASS verification (owned by GttsDiff1); scripts71_fixtures.mjs loads these after the baseline 674.', fixtures: [] };
  if (existsSync(path)) {
    try {
      const old = JSON.parse(readFileSync(path, 'utf8'));
      if (old && Array.isArray(old.fixtures)) data = { ...old, fixtures: old.fixtures };
    } catch {}
  }
  if (!Array.isArray(data.fixtures)) data.fixtures = [];
  const names = new Set(data.fixtures.map((e) => e.fixture?.name));
  let added = 0;
  for (const row of newFixtureRows) {
    if (names.has(row.fixture.name)) continue;
    names.add(row.fixture.name);
    data.fixtures.push(row);
    added++;
  }
  mkdirSync(dirname(path), { recursive: true });
  writeFileSync(path, JSON.stringify(data, null, 2) + '\n');
  return { total: data.fixtures.length, added };
}

export function runExpansion({
  kinds = ['root', 'method', 'func-typed'],
  scriptFilter = null,
  variant = 'a',
  limit = null,
  offset = 0,
  outFile = join(repoRoot, 'work', 'gtts-diff', 'scripts71-expanded.json'),
  hitsFile = join(repoRoot, 'work', 'gtts-diff', 'scripts71-expanded-hits.json'),
  recordManifest = false,
  manifestFile = EXTRA_MANIFEST,
  recompiledRunner = process.env.GT_RECOMPILED_RUNNER || join(repoRoot, 'work', 'gtts-diff', 'gt_headless_oracle_stable'),
  quiet = false,
} = {}) {
  const harnessVersion = readHarnessVersion();
  const candidates = generateExpansionCandidates({ kinds, scriptFilter, variant });
  let selected = candidates;
  const start = Math.max(0, offset | 0);
  if (start > 0) selected = selected.slice(start);
  if (limit != null && limit >= 0) selected = selected.slice(0, limit);
  const recRunner = findRunner('recompiled', recompiledRunner);
  const hitsDir = join(repoRoot, 'work', 'gtts-diff', 'expanded-hits');
  mkdirSync(hitsDir, { recursive: true });
  const rows = [];
  const passingFixtures = [];
  const passingHitsByScript = {};
  const counts = { pass: 0, fail: 0, inconclusive: 0, unproven: 0, referenceInvalid: 0, readableCrashes: 0, gttsCrashes: 0 };
  const byKind = {};
  const failures = [];
  let i = 0;
  for (const f of selected) {
    i++;
    const hf = join(hitsDir, `${f.fixture.name}.hits.json`);
    const g = runGttsFixture(f.fixtureFile, { extraArgs: ['--hits-out', hf] });
    const r = runReadableFixture(f.fixtureFile);
    const rec = recRunner ? runRecompiledFixture(f.fixtureFile, { runner: recRunner }) : { available: false, reason: 'recompiled runner not found', trace: null };
    const row = classifyRow(f, g, r, rec, recRunner);
    rows.push(row);
    const k = (byKind[f.kind] ||= { pass: 0, fail: 0, inconclusive: 0, unproven: 0, referenceInvalid: 0, readableCrashes: 0, gttsCrashes: 0, total: 0 });
    k.total++;
    if (row.readableCrash) { counts.readableCrashes++; k.readableCrashes++; }
    if (row.gttsCrash) { counts.gttsCrashes++; k.gttsCrashes++; }
    if (row.verdict === 'PASS') {
      counts.pass++;
      k.pass++;
      const pcs = readHits(hf);
      const fixtureRow = {
        fixture: f.fixture,
        script: f.script,
        frame: f.frame,
        coverageFrame: f.coverageFrame,
        verified: {
          harnessVersion,
          verdict: 'PASS',
          reference: recRunner,
          gttsOk: true,
          readableOk: true,
          recompiledOk: true,
          hits: pcs.length,
        },
      };
      passingFixtures.push(fixtureRow);
      const list = passingHitsByScript[f.script] || (passingHitsByScript[f.script] = []);
      for (const pc of pcs) list.push({ frame: f.coverageFrame, pc });
    } else if (row.verdict === 'FAIL') {
      counts.fail++;
      k.fail++;
      failures.push({ kind: f.kind, script: f.script, function: f.fixture.entry.name, frame: f.frame, reason: row.reason, clauses: row.clauses, mismatchCount: row.mismatchCount, mismatches: row.mismatches, gtts: row.gtts, readable: row.readable, recompiled: row.recompiled });
    } else if (row.verdict === 'UNPROVEN_RECOMPILED_UNAVAILABLE') {
      counts.unproven++;
      k.unproven++;
    } else {
      counts.inconclusive++;
      k.inconclusive++;
      if (row.referenceInvalid) { counts.referenceInvalid++; k.referenceInvalid++; }
    }
    if (!quiet && (i % 25 === 0 || i === selected.length)) {
      process.stderr.write(`[scripts71-expand] ${i}/${selected.length} pass=${counts.pass} fail=${counts.fail} inconclusive=${counts.inconclusive}\n`);
    }
  }
  let manifest = null;
  if (recordManifest) manifest = mergeManifest(manifestFile, passingFixtures);
  writeFileSync(hitsFile, JSON.stringify(passingHitsByScript) + '\n');

  // Coverage: merge baseline direct hits with every passing fixture currently in
  // the manifest (per-fixture hits files in expanded-hits/) plus this batch.
  const allPassingHitsByScript = {};
  let manifestPassingWithHits = 0;
  let manifestPassingMissingHits = 0;
  if (existsSync(manifestFile)) {
    try {
      const current = JSON.parse(readFileSync(manifestFile, 'utf8'));
      for (const item of current.fixtures || []) {
        const name = item?.fixture?.name;
        if (!name) continue;
        const hf = join(hitsDir, `${name}.hits.json`);
        if (!existsSync(hf)) { manifestPassingMissingHits++; continue; }
        manifestPassingWithHits++;
        const list = allPassingHitsByScript[item.script] || (allPassingHitsByScript[item.script] = []);
        for (const pc of readHits(hf)) list.push({ frame: item.coverageFrame, pc });
      }
    } catch {}
  }
  for (const [script, list] of Object.entries(passingHitsByScript)) {
    if (!recordManifest) {
      const arr = allPassingHitsByScript[script] || (allPassingHitsByScript[script] = []);
      arr.push(...list);
    }
  }
  const mergedHits = {};
  const baseHitsPath = join(repoRoot, 'work', 'gtts-diff', 'scripts71-hits.json');
  if (existsSync(baseHitsPath)) {
    try {
      const base = JSON.parse(readFileSync(baseHitsPath, 'utf8'));
      for (const [script, list] of Object.entries(base)) mergedHits[script] = [...list];
    } catch {}
  }
  for (const [script, list] of Object.entries(allPassingHitsByScript)) {
    const arr = mergedHits[script] || (mergedHits[script] = []);
    arr.push(...list);
  }
  writeFileSync(join(repoRoot, 'work', 'gtts-diff', 'scripts71-hits-expanded.json'), JSON.stringify(mergedHits) + '\n');
  writeFileSync(join(repoRoot, 'work', 'gtts-diff', 'scripts71-expanded-passing-hits-all.json'), JSON.stringify(allPassingHitsByScript) + '\n');
  const covReport = reportScripts({ hitsByScript: mergedHits });
  const expandedCovReport = reportScripts({ hitsByScript: allPassingHitsByScript });
  const summary = {
    counts,
    byKind,
    manifestFixtures: manifest?.total ?? null,
    manifestAdded: manifest?.added ?? null,
    manifestPassingWithHits,
    manifestPassingMissingHits,
    coverageBaselinePlusPassing: covReport.summary,
    coveragePassingExpandedOnly: expandedCovReport.summary,
    scriptsWithCoverageBaselinePlusPassing: covReport.scripts.filter((s) => s.blocksCovered > 0).length,
    scriptsMeetingBarBaselinePlusPassing: covReport.scripts.filter((s) => s.meetsBar).length,
    manifest,
  };
  mkdirSync(dirname(outFile), { recursive: true });
  writeFileSync(outFile, JSON.stringify({ suite: 'scripts71-expanded', harnessVersion, batch: { kinds, variant, scriptFilter, offset: start, limit, totalCandidates: candidates.length, selected: selected.length }, engines: { gtts: true, readable: true, recompiled: !!recRunner, recompiledRunner: recRunner }, counts, byKind, summary, failures, manifest, rows }, null, 2) + '\n');
  return { counts, byKind, summary, failures, rows, passingFixtures, manifest };
}

function main(argv) {
  let kinds = ['root', 'method', 'func-typed'];
  let scriptFilter = null, variant = 'a', limit = null, offset = 0, quiet = false, recordManifest = false;
  let outFile = null, hitsFile = null, manifestFile = EXTRA_MANIFEST;
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--kinds') kinds = argv[++i].split(',').map((s) => s.trim()).filter(Boolean);
    else if (a === '--script') scriptFilter = argv[++i];
    else if (a === '--variant') variant = argv[++i];
    else if (a === '--limit') limit = Number(argv[++i]);
    else if (a === '--offset') offset = Number(argv[++i]);
    else if (a === '--out') outFile = resolve(argv[++i]);
    else if (a === '--hits-out') hitsFile = resolve(argv[++i]);
    else if (a === '--record-manifest') recordManifest = true;
    else if (a === '--manifest') manifestFile = resolve(argv[++i]);
    else if (a === '--json') quiet = true;
    else if (a === '-h' || a === '--help') {
      console.log('usage: node tools/gtts/diff/scripts71_expand.mjs [--kinds root,method,func-typed] [--script <substr>] [--variant a|b] [--limit N] [--offset N] [--record-manifest] [--manifest <file>] [--out <file>] [--hits-out <file>] [--json]');
      return 0;
    } else throw new Error(`unexpected arg ${a}`);
  }
  const result = runExpansion({ kinds, scriptFilter, variant, limit, offset, recordManifest, manifestFile, ...(outFile ? { outFile } : {}), ...(hitsFile ? { hitsFile } : {}), quiet });
  if (quiet) {
    process.stdout.write(JSON.stringify({ counts: result.counts, byKind: result.byKind, summary: result.summary, manifest: result.manifest, failures: result.failures.slice(0, 20) }, null, 2) + '\n');
  } else {
    console.log(`expanded total=${result.rows.length} pass=${result.counts.pass} fail=${result.counts.fail} inconclusive=${result.counts.inconclusive} unproven=${result.counts.unproven} referenceInvalid=${result.counts.referenceInvalid} readableCrashes=${result.counts.readableCrashes}`);
    console.log(`byKind ${JSON.stringify(result.byKind)}`);
    console.log(`coverage baseline+passing=${result.summary.coverageBaselinePlusPassing.blocksCovered}/${result.summary.coverageBaselinePlusPassing.blocks} scriptsWithCoverage=${result.summary.scriptsWithCoverageBaselinePlusPassing} scriptsMeetingBar=${result.summary.scriptsMeetingBarBaselinePlusPassing}`);
  }
  return 0;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try { process.exitCode = main(process.argv.slice(2)); }
  catch (err) { console.error(err.stack || String(err)); process.exitCode = 2; }
}
