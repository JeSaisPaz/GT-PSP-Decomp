#!/usr/bin/env node
// G4 differential driver: coverage report, direct fixture execution and comparison.
//   node tools/gtts/diff/run.mjs --suite scripts71|mod-fixtures --json
// Engines: gtts (gt_adhoc_run --vm gtts), readable (gt_adhoc_run --vm readable via the
// readable-C adapter), recompiled oracle traces captured in gt_headless/gt_play.
import { readFileSync, writeFileSync, mkdirSync, existsSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { join, dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { reportScripts } from './coverage.mjs';
import { compareTraces } from './compare.mjs';
import { runGttsFixture } from './engines/gtts.mjs';
import { runReadableFixture } from './engines/readable.mjs';
import { runRecompiledFixture } from './engines/recompiled.mjs';
import { listFixtures, readHarnessVersion, loadFixture, findRunner } from './engines/common.mjs';
import { generateScriptFixtures } from './scripts71_fixtures.mjs';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..');

export function runModFixtures({ runner = null, fixturesDir = join(repoRoot, 'tests', 'gtts', 'diff', 'fixtures'), compareOpts = {} } = {}) {
  const harnessVersion = readHarnessVersion();
  const files = listFixtures(fixturesDir);
  const recRunner = findRunner('recompiled', runner);
  const rows = [];
  let mismatches = 0;
  let threeWayMismatches = 0;
  let threeWayPass = 0;
  let threeWayInconclusive = 0;
  let threeWayUnproven = 0;
  const engineAvailability = { gtts: null, readable: null, recompiled: null };
  for (const file of files) {
    const { fixture } = loadFixture(file);
    const g = runGttsFixture(file, { runner });
    const r = runReadableFixture(file, { runner });
    const rec = recRunner ? runRecompiledFixture(file, { runner: recRunner }) : { available: false, ok: false, reason: 'recompiled_runner_not_found: no standalone recompiled adhoc runner (GT_RECOMPILED_RUNNER or build/runtime/gt_adhoc_recomp_run); gt_headless/gt_play have no direct fixture harness', trace: null };
    if (!g.available) engineAvailability.gtts = false;
    else engineAvailability.gtts = engineAvailability.gtts !== false;
    if (!r.available) engineAvailability.readable = false;
    else engineAvailability.readable = engineAvailability.readable !== false;
    if (!rec.available) engineAvailability.recompiled = false;
    else engineAvailability.recompiled = engineAvailability.recompiled !== false;
    let verdict = null;
    let clauses = [];
    let mismatchCount = 0;
    if (g.available && r.available && g.trace && r.trace) {
      const cmp = compareTraces(g.trace, r.trace, compareOpts);
      verdict = cmp.verdict;
      clauses = cmp.clauses;
      mismatchCount = cmp.mismatchCount;
      if (verdict === 'FAIL') mismatches += mismatchCount;
    }
    let threeWay = 'UNPROVEN_RECOMPILED_UNAVAILABLE';
    let threeWayClauses = [];
    let threeWayMismatchCount = 0;
    if (verdict === 'FAIL') {
      threeWay = 'FAIL';
      threeWayClauses = clauses;
      threeWayMismatchCount = mismatchCount;
    } else if (rec.available && rec.trace && g.trace && r.trace && verdict === 'PASS') {
      const cg = compareTraces(g.trace, rec.trace, compareOpts);
      const cr = compareTraces(r.trace, rec.trace, compareOpts);
      if (cg.verdict !== 'PASS' || cr.verdict !== 'PASS') {
        threeWay = 'FAIL';
        threeWayClauses = [...new Set([...cg.clauses, ...cr.clauses])];
        threeWayMismatchCount = cg.mismatchCount + cr.mismatchCount;
      } else if (g.trace.result?.ok === true && r.trace.result?.ok === true && rec.trace.result?.ok === true) {
        threeWay = 'PASS';
        threeWayPass++;
      } else {
        threeWay = 'INCONCLUSIVE';
        threeWayInconclusive++;
      }
    } else if (rec.available && rec.trace && (verdict === 'INCONCLUSIVE' || verdict === 'NO_ENGINE')) {
      threeWay = 'INCONCLUSIVE';
      threeWayInconclusive++;
    } else {
      threeWay = 'UNPROVEN_RECOMPILED_UNAVAILABLE';
      threeWayUnproven++;
    }
    if (threeWay === 'FAIL') threeWayMismatches += threeWayMismatchCount;
    rows.push({
      fixture: fixture.name,
      file: fixture.module,
      kind: fixture.kind ?? 'unknown',
      engines: {
        gtts: { available: g.available, ok: g.ok, adhoc_vm: 'gtts', error: g.error ?? g.reason ?? null },
        readable: { available: r.available, ok: r.ok, adhoc_vm: 'readable', error: r.error ?? r.reason ?? null },
        recompiled: { available: rec.available, ok: rec.ok, adhoc_vm: 'recompiled', error: rec.error ?? rec.reason ?? null },
      },
      verdict: verdict ?? 'NO_ENGINE',
      threeWay,
      threeWayClauses,
      threeWayMismatchCount,
      clauses,
      mismatchCount,
    });
  }
  const unavailable = rows.filter((x) => x.verdict === 'NO_ENGINE').length;
  return {
    suite: 'mod-fixtures',
    harnessVersion,
    fixtures: rows.length,
    fixturesExecuted: rows.length - unavailable,
    mismatches,
    threeWayMismatches,
    threeWay: { pass: threeWayPass, inconclusive: threeWayInconclusive, unprovenRecompiledUnavailable: threeWayUnproven, fail: rows.filter((r) => r.threeWay === 'FAIL').length },
    unreasonedGaps: null,
    engines: {
      gtts: { label: 'adhoc_vm:gtts', available: engineAvailability.gtts !== false },
      readable: { label: 'adhoc_vm:readable', available: engineAvailability.readable !== false },
      recompiled: { label: 'adhoc_vm:recompiled', available: !!recRunner, runner: recRunner, note: recRunner ? null : 'no standalone recompiled adhoc runner; gt_headless/gt_play have no direct fixture harness' },
    },
    status: rows.length === 0 ? 'no_fixtures' : unavailable === rows.length ? 'engines_unavailable' : 'executed',
    rows,
  };
}

// G6 opt-fixtures suite: compile each optimiser fixture unoptimised and
// optimised and compare semantic results/native calls/errors across both
// builds and engines (unoptimised/optimised gtts; readable when its VM supports
// the opcodes). The optimiser's instruction-count gate lives in opt.test.mjs.
export function runOptFixtures({ runner = null } = {}) {
  const harnessVersion = readHarnessVersion();
  const specPath = join(repoRoot, 'tools', 'gtts', 'compiler', 'tests', 'opt', 'fixtures.json');
  const spec = JSON.parse(readFileSync(specPath, 'utf8'));
  const cli = join(repoRoot, 'tools', 'gtts', 'gtts.mjs');
  const outDir = join(repoRoot, 'work', 'gtts-diff', 'opt');
  mkdirSync(outDir, { recursive: true });
  const gttsRunner = findRunner('gtts', runner);
  const readableRunner = findRunner('readable', runner);
  const rows = [];
  let mismatches = 0;
  const semantic = (raw) => ({
    state: raw?.state ?? null,
    result: raw?.result ?? null,
    error: raw?.error ?? null,
    nativeCalls: raw?.nativeCalls ?? [],
  });
  const same = (a, b) => JSON.stringify(a) === JSON.stringify(b);
  const run = (engine, bin, adc, entry) => {
    if (!bin) return { available: false, ok: false, reason: 'runner_not_found' };
    const r = spawnSync(bin, [adc, '--vm', engine, '--fn', entry, '--json'], {
      cwd: repoRoot, encoding: 'utf8', timeout: 60000,
    });
    let json = null;
    try { json = JSON.parse(r.stdout); } catch {}
    if (!json) return { available: true, ok: false, error: `bad json exit=${r.status}: ${(r.stderr || r.stdout || '').slice(0, 200)}` };
    if (json.error && /unsupported opcode/i.test(json.error.message || '')) {
      return { available: false, ok: false, reason: 'readable_opcode_unsupported' };
    }
    return { available: true, ok: r.status === 0 && json.state === 'done' && !json.error, json };
  };
  for (const fx of spec.fixtures) {
    const ts = join(repoRoot, 'tools', 'gtts', 'compiler', 'tests', 'opt', fx.file);
    const off = join(outDir, `${fx.name}.off.adc`);
    const opt = join(outDir, `${fx.name}.opt.adc`);
    const compile = (out, mode) => spawnSync(process.execPath, [cli, 'build', ts, '-o', out, '--mode', 'mod', '--opt', mode, '--json'], {
      cwd: repoRoot, encoding: 'utf8', timeout: 120000,
    });
    const cOff = compile(off, 'off');
    const cOpt = compile(opt, 'all');
    let compileOk = cOff.status === 0 && cOpt.status === 0;
    let rowMismatch = 0;
    for (const [label, c] of [['off', cOff], ['opt', cOpt]]) {
      if (c.status !== 0) {
        rowMismatch++;
        rowMismatch += 0;
        void label;
      }
    }
    let gOff = { available: false, ok: false };
    let gOpt = { available: false, ok: false };
    let rOff = { available: false, ok: false };
    let rOpt = { available: false, ok: false };
    if (compileOk) {
      gOff = run('gtts', gttsRunner, off, fx.entry);
      gOpt = run('gtts', gttsRunner, opt, fx.entry);
      rOff = run('readable', readableRunner, off, fx.entry);
      rOpt = run('readable', readableRunner, opt, fx.entry);
      if (!gOff.ok || !gOpt.ok) rowMismatch++;
      else if (!same(semantic(gOff.json), semantic(gOpt.json))) rowMismatch++;
      if (gOpt.ok && rOpt.ok && !same(semantic(gOpt.json), semantic(rOpt.json))) rowMismatch++;
      if (rOff.ok && rOpt.ok && !same(semantic(rOff.json), semantic(rOpt.json))) rowMismatch++;
      if (fx.expect && gOpt.ok) {
        const v = gOpt.json.result;
        if (fx.expect.type === 'int' && (v?.t !== 'num' || v.kind !== 'int' ||
            BigInt(v.bits) !== BigInt.asUintN(32, BigInt(fx.expect.value)))) rowMismatch++;
      }
    }
    mismatches += rowMismatch;
    rows.push({
      fixture: fx.name,
      file: `tools/gtts/compiler/tests/opt/${fx.file}`,
      entry: fx.entry,
      pass: fx.pass,
      hot: Boolean(fx.hot),
      engines: {
        gtts: {
          available: gOff.available && gOpt.available,
          unoptimised: gOff.ok,
          optimised: gOpt.ok,
          error: gOff.error ?? gOpt.error ?? null,
        },
        readable: {
          available: rOff.available && rOpt.available,
          unoptimised: rOff.ok,
          optimised: rOpt.ok,
          note: !rOff.available || !rOpt.available ? 'unsupported_opcodes' : null,
        },
      },
      verdict: rowMismatch === 0 ? 'PASS' : 'FAIL',
      mismatchCount: rowMismatch,
    });
  }
  const executed = rows.filter((r) => r.engines.gtts.available && r.engines.gtts.optimised).length;
  return {
    suite: 'opt-fixtures',
    harnessVersion,
    fixtures: rows.length,
    fixturesExecuted: executed,
    mismatches,
    unreasonedGaps: null,
    engines: {
      gtts: { label: 'adhoc_vm:gtts', available: rows.every((r) => r.engines.gtts.available) },
      readable: {
        label: 'adhoc_vm:readable',
        available: rows.every((r) => r.engines.readable.available),
        note: 'readable C VM currently rejects some mod opcodes; supported fixtures are compared',
      },
      recompiled: { label: 'adhoc_vm:recompiled', available: false, note: 'oracle path is headless runtime; mod opt fixtures compare standalone gtts/readable' },
    },
    status: rows.length === 0 ? 'no_fixtures' : executed === 0 ? 'engines_unavailable' : 'executed',
    rows,
  };
}

export function runScripts71({ hitsByScript = null, gapFile = join(here, 'coverage_gaps.json'), runner = null, executeDirect = true } = {}) {
  const harnessVersion = readHarnessVersion();
  let directFixtures = 0;
  let directExecuted = 0;
  let directOk = 0;
  if (executeDirect && !hitsByScript) {
    const bin = findRunner('gtts', runner);
    if (bin) {
      const fixtures = generateScriptFixtures();
      directFixtures = fixtures.length;
      const hitsDir = join(repoRoot, 'work', 'gtts-diff', 'scripts71-hits');
      mkdirSync(hitsDir, { recursive: true });
      const merged = {};
      for (const f of fixtures) {
        const hitsFile = join(hitsDir, `${f.fixture.name}.hits.json`);
        const r = spawnSync(bin, [f.moduleAbs, '--vm', 'gtts', '--fixture', f.fixtureFile, '--hits-out', hitsFile, '--json'], {
          cwd: repoRoot, encoding: 'utf8', timeout: 60000,
        });
        if (existsSync(hitsFile)) {
          try {
            const parsed = JSON.parse(readFileSync(hitsFile, 'utf8'));
            const list = merged[f.script] || (merged[f.script] = []);
            for (const pc of parsed.pcs || []) list.push({ frame: f.coverageFrame, pc });
          } catch {}
        }
        let raw = null;
        try { raw = JSON.parse(r.stdout); } catch {}
        if (raw) {
          directExecuted += 1;
          if (raw.ok) directOk += 1;
        }
      }
      hitsByScript = merged;
    }
  }
  const cov = reportScripts({ gapsFile: gapFile, hitsByScript });
  return {
    suite: 'scripts71',
    harnessVersion,
    scripts: cov.summary.scripts,
    scriptsExecuted: hitsByScript ? Object.keys(hitsByScript).length : 0,
    directFixtures,
    directExecuted,
    directOk,
    mismatches: 0,
    coverage: cov.summary,
    unreasonedGaps: cov.summary.unreasonedGaps,
    schemaErrors: cov.schemaErrors,
    status: cov.summary.gatePassed ? 'covered' : hitsByScript ? 'incomplete_coverage' : 'awaiting_route_suite',
    engines: {
      gtts: { label: 'adhoc_vm:gtts' },
      readable: { label: 'adhoc_vm:readable' },
      recompiled: { label: 'adhoc_vm:recompiled' },
    },
    scriptsDetail: cov.scripts.map((s) => ({
      path: s.path,
      sha256: s.sha256,
      frames: s.frames,
      instructions: s.instructions,
      blocks: s.blocks,
      blocksCovered: s.blocksCovered,
      coveragePercent: s.coveragePercent,
      requiredPercent: s.requiredPercent,
      meetsBar: s.meetsBar,
      unreasonedGaps: s.unreasonedGaps,
    })),
  };
}

function parseArgs(argv) {
  const out = { suite: 'mod-fixtures', json: false, gate: false, runner: null, hits: null, out: null };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--suite') out.suite = argv[++i];
    else if (a === '--json') out.json = true;
    else if (a === '--gate') out.gate = true;
    else if (a === '--runner') out.runner = resolve(argv[++i]);
    else if (a === '--hits') out.hits = resolve(argv[++i]);
    else if (a === '--out') out.out = resolve(argv[++i]);
    else if (a === '-h' || a === '--help') out.help = true;
    else throw new Error(`unexpected argument: ${a}`);
  }
  return out;
}

function main(argv) {
  const args = parseArgs(argv);
  if (args.help) {
    console.log('usage: node tools/gtts/diff/run.mjs --suite scripts71|mod-fixtures|opt-fixtures [--json] [--gate] [--runner <bin>] [--hits <hits.json>] [--out <report.json>]');
    return 0;
  }
  let report;
  if (args.suite === 'scripts71') {
    const hitsByScript = args.hits ? JSON.parse(readFileSync(args.hits, 'utf8')) : null;
    report = runScripts71({ hitsByScript });
  } else if (args.suite === 'mod-fixtures') {
    report = runModFixtures({ runner: args.runner });
  } else if (args.suite === 'opt-fixtures') {
    report = runOptFixtures({ runner: args.runner });
  } else {
    throw new Error(`unknown suite: ${args.suite}`);
  }
  mkdirSync(join(repoRoot, 'work', 'gtts-diff'), { recursive: true });
  const outPath = args.out || join(repoRoot, 'work', 'gtts-diff', `report-${args.suite}.json`);
  writeFileSync(outPath, JSON.stringify(report, null, 2) + '\n');
  if (args.json) process.stdout.write(JSON.stringify(report, null, 2) + '\n');
  else {
    console.log(`suite=${report.suite} harness=${report.harnessVersion} status=${report.status} fixtures=${report.fixtures ?? '-'} mismatches=${report.mismatches} unreasonedGaps=${report.unreasonedGaps ?? '-'}`);
    if (report.coverage) console.log(`scripts=${report.scripts} blocks=${report.coverage.blocks} scriptsMeetingBar=${report.coverage.scriptsMeetingBar}/${report.scripts}`);
  }
  if (args.gate) {
    if (report.mismatches > 0) return 1;
    if (report.suite === 'scripts71' && (!report.coverage.gatePassed || report.scriptsExecuted !== report.scripts)) return 1;
    if (report.suite === 'mod-fixtures' && report.status !== 'executed') return 1;
    if (report.suite === 'opt-fixtures' && report.status !== 'executed') return 1;
  }
  return 0;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try {
    process.exitCode = main(process.argv.slice(2));
  } catch (err) {
    console.error(err.stack || String(err));
    process.exitCode = 2;
  }
}
