#!/usr/bin/env node
// Compare real-route gtts-route-trace-v1 traces for the three Adhoc VM engines.
// A trace with no executed modules/events is BLOCKED (never PASS): the runtime
// cannot currently dispatch gtts/readable VM entry points yet, so those runs
// stop at the first redirected entry with an explicit diagnostic.
import { existsSync, readFileSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { repoRoot, reportScripts } from './coverage.mjs';
import {
  frameKeyMap,
  loadRouteTrace,
  resolveModuleScript,
  routeHitsByScript,
  scriptPathIndex,
} from './route_trace.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const ENGINES = ['recompiled', 'gtts', 'readable'];

function canonicalTrace(engine, trace, index) {
  const keys = frameKeyMap(trace);
  const byId = new Map(trace.frames.map((f) => [f.id, f]));
  const moduleScript = new Map();
  for (const m of trace.modules) moduleScript.set(m.id, resolveModuleScript(m, index));
  const threadOrd = new Map();
  const eventTokens = [];
  let unmatchedEvents = 0;
  for (const ev of trace.events) {
    if (!Array.isArray(ev) || ev.length < 4) continue;
    const [tid, fid, pc, op] = ev;
    const f = byId.get(fid);
    const script = f ? moduleScript.get(f.module) : null;
    if (!f || !script) {
      unmatchedEvents++;
      continue;
    }
    if (!threadOrd.has(tid)) threadOrd.set(tid, threadOrd.size + 1);
    eventTokens.push(`${script}|${keys.get(fid)}|${pc}|${op}|t${threadOrd.get(tid)}`);
  }
  const hits = routeHitsByScript(trace, { index });
  const hitKeys = [];
  for (const [script, list] of Object.entries(hits.hitsByScript)) {
    for (const h of list) hitKeys.push(`${script}|${h.frame}|${h.pc}`);
  }
  hitKeys.sort();
  const mappedModules = trace.modules.map((m) => moduleScript.get(m.id)).filter(Boolean);
  return {
    engine,
    trace,
    eventTokens,
    hitKeys,
    hitSet: new Set(hitKeys),
    mappedModules,
    unmatchedEvents,
    hitInfo: hits,
  };
}

function summarize(engine, path, canon, reasonOverride) {
  if (!canon) {
    return {
      engine,
      path,
      status: 'missing',
      reason: reasonOverride || 'trace file not found',
      events: 0,
      hits: 0,
      modules: 0,
      frames: 0,
    };
  }
  const t = canon.trace;
  const summary = t.summary || {};
  const events = Number.isInteger(summary.events) ? summary.events : t.events.length;
  const modules = Number.isInteger(summary.modules) ? summary.modules : t.modules.length;
  const frames = Number.isInteger(summary.frames) ? summary.frames : t.frames.length;
  const hits = Number.isInteger(summary.hits) ? summary.hits : t.hits.length;
  const executed = events > 0 && modules > 0;
  return {
    engine,
    path,
    status: executed ? 'executed' : 'blocked',
    reason: executed ? null : reasonOverride || 'no Adhoc VM execution recorded (events=0, modules=0)',
    traceEngine: t.engine ?? summary.engine ?? null,
    events,
    hits,
    modules,
    mappedModules: canon.mappedModules.length,
    frames,
    vblanks: summary.vblanks ?? null,
    finishFrame: summary.finishFrame ?? null,
    unmatchedEvents: canon.unmatchedEvents,
    uniqueHits: canon.hitSet.size,
  };
}

export function compareRoutes({ traces = {}, reasons = {}, baseDir = join(repoRoot, 'extracted', 'vol'), gapsFile = join(here, 'coverage_gaps.json') } = {}) {
  const index = scriptPathIndex(baseDir);
  const canonByEngine = {};
  const summaries = [];
  for (const engine of ENGINES) {
    const path = traces[engine] ? resolve(traces[engine]) : null;
    let canon = null;
    if (path && existsSync(path)) {
      const trace = loadRouteTrace(path);
      canon = canonicalTrace(engine, trace, index);
    }
    canonByEngine[engine] = canon;
    summaries.push(summarize(engine, path, canon, reasons[engine]));
  }
  const available = summaries.filter((s) => s.status === 'executed').map((s) => s.engine);
  const blocked = summaries.filter((s) => s.status !== 'executed').map((s) => ({ engine: s.engine, status: s.status, reason: s.reason }));
  const mismatches = [];
  let verdict = 'BLOCKED';
  if (available.length >= 2) {
    const base = canonByEngine[available[0]];
    for (const other of available.slice(1)) {
      const rhs = canonByEngine[other];
      // Compare canonical event sequences first, then unique hit sets.
      const n = Math.min(base.eventTokens.length, rhs.eventTokens.length);
      let firstDiv = -1;
      for (let i = 0; i < n; i++) {
        if (base.eventTokens[i] !== rhs.eventTokens[i]) {
          firstDiv = i;
          break;
        }
      }
      if (firstDiv < 0 && base.eventTokens.length !== rhs.eventTokens.length) firstDiv = n;
      if (firstDiv >= 0) {
        mismatches.push({
          class: 'event_sequence',
          left: available[0],
          right: other,
          index: firstDiv,
          leftEvent: base.eventTokens[firstDiv] ?? null,
          rightEvent: rhs.eventTokens[firstDiv] ?? null,
          leftEvents: base.eventTokens.length,
          rightEvents: rhs.eventTokens.length,
        });
      }
      const onlyLeft = [];
      for (const k of base.hitSet) if (!rhs.hitSet.has(k)) onlyLeft.push(k);
      const onlyRight = [];
      for (const k of rhs.hitSet) if (!base.hitSet.has(k)) onlyRight.push(k);
      if (onlyLeft.length || onlyRight.length) {
        mismatches.push({
          class: 'hit_set',
          left: available[0],
          right: other,
          onlyLeftCount: onlyLeft.length,
          onlyRightCount: onlyRight.length,
          onlyLeftSample: onlyLeft.slice(0, 10),
          onlyRightSample: onlyRight.slice(0, 10),
        });
      }
      const lm = base.mappedModules.join('\n');
      const rm = rhs.mappedModules.join('\n');
      if (lm !== rm) {
        mismatches.push({
          class: 'module_set',
          left: available[0],
          right: other,
          leftModules: base.mappedModules,
          rightModules: rhs.mappedModules,
        });
      }
    }
    verdict = mismatches.length === 0 && blocked.length === 0 ? 'PASS' : mismatches.length ? 'FAIL' : 'BLOCKED';
  }
  const coverageByEngine = {};
  for (const engine of available) {
    const report = reportScripts({ baseDir, gapsFile, hitsByScript: canonByEngine[engine].hitInfo.hitsByScript });
    coverageByEngine[engine] = {
      blocksCovered: report.summary.blocksCovered,
      blocks: report.summary.blocks,
      scriptsExecuted: Object.keys(canonByEngine[engine].hitInfo.hitsByScript).length,
      scriptsMeetingBar: report.summary.scriptsMeetingBar,
      gatePassed: report.summary.gatePassed,
    };
  }
  return {
    schema: 'gtts-route-compare-v1',
    harnessVersion: safeHarnessVersion(),
    verdict,
    engines: summaries,
    available,
    blocked,
    compared: available.length >= 2,
    mismatches,
    coverageByEngine,
  };
}

function safeHarnessVersion() {
  try {
    return readFileSync(join(repoRoot, 'work', 'gtts-diff', 'HARNESS_VERSION'), 'utf8').trim();
  } catch {
    return null;
  }
}

function main(argv) {
  const traces = {};
  const reasons = {};
  let out = null;
  let json = false;
  let baseDir = join(repoRoot, 'extracted', 'vol');
  let gapsFile = join(here, 'coverage_gaps.json');
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--trace') {
      const spec = argv[++i];
      const eq = spec.indexOf('=');
      if (eq < 0) throw new Error('--trace expects <engine>=<path>');
      traces[spec.slice(0, eq)] = spec.slice(eq + 1);
    } else if (a === '--reason') {
      const spec = argv[++i];
      const eq = spec.indexOf('=');
      if (eq < 0) throw new Error('--reason expects <engine>=<text>');
      reasons[spec.slice(0, eq)] = spec.slice(eq + 1);
    } else if (a === '--out') out = resolve(argv[++i]);
    else if (a === '--base-dir') baseDir = resolve(argv[++i]);
    else if (a === '--gaps') gapsFile = resolve(argv[++i]);
    else if (a === '--json') json = true;
    else if (a === '-h' || a === '--help') {
      console.log('usage: node tools/gtts/diff/route_compare.mjs [--trace <engine>=<file>]... [--reason <engine>=<text>]... [--out <file>] [--json]');
      return 0;
    } else throw new Error(`unexpected argument: ${a}`);
  }
  if (Object.keys(traces).length === 0) {
    traces.recompiled = join(repoRoot, 'work', 'gtts-diff', 'route-recompiled.json');
    traces.gtts = join(repoRoot, 'work', 'gtts-diff', 'route-gtts.json');
    traces.readable = join(repoRoot, 'work', 'gtts-diff', 'route-readable.json');
  }
  const report = compareRoutes({ traces, reasons, baseDir, gapsFile });
  if (out) writeFileSync(out, JSON.stringify(report, null, 2) + '\n');
  if (json) {
    process.stdout.write(JSON.stringify(report, null, 2) + '\n');
  } else {
    const eng = report.engines.map((e) => `${e.engine}:${e.status}(events=${e.events},hits=${e.uniqueHits ?? 0},modules=${e.modules})`).join(',');
    console.log(`route-compare verdict=${report.verdict} compared=${report.compared} engines=${eng} mismatches=${report.mismatches.length}`);
    for (const b of report.blocked) console.log(`blocked ${b.engine}: ${b.status} ${b.reason || ''}`);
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
