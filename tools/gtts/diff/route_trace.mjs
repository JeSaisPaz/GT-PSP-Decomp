#!/usr/bin/env node
// Real-route Adhoc trace -> per-script decompiler-CFG bytecode coverage.
//
// Input is the gtts-route-trace-v1 JSON written by runtime/adhoc/route_trace.cpp
// (gt_headless --adhoc-trace-json <out>).  Trace frames are keyed structurally
// (module, parent frame id, child instruction slot + opcode) so this tool maps
// them to the exact frame keys coverage.mjs computes (root, i:OP, .../j:OP).
import { readFileSync, writeFileSync } from 'node:fs';
import { basename, join, relative, resolve, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
import { OPCODES } from '../../adhoc/lib/opcodes.mjs';
import {
  analyzeScript,
  findScripts,
  loadGapRegistry,
  reportScripts,
  repoRoot,
} from './coverage.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const OPNAME = OPCODES.map((e) => e.name);

export function fnv1a64(bytes) {
  let h = 0xcbf29ce484222325n;
  const prime = 0x100000001b3n;
  for (const b of bytes) {
    h ^= BigInt(b);
    h = (h * prime) & 0xffffffffffffffffn;
  }
  return h.toString(16).padStart(16, '0');
}

export function loadRouteTrace(file) {
  const trace = JSON.parse(readFileSync(file, 'utf8'));
  if (trace.schema !== 'gtts-route-trace-v1') {
    throw new Error(`unsupported route trace schema ${JSON.stringify(trace.schema)} in ${file}`);
  }
  if (!Array.isArray(trace.events) || !Array.isArray(trace.modules) || !Array.isArray(trace.frames)) {
    throw new Error(`route trace ${file} is missing events/modules/frames arrays`);
  }
  return trace;
}

export function frameKeyMap(trace) {
  const frames = trace.frames;
  const byId = new Map(frames.map((f) => [f.id, f]));
  const keys = new Map();
  const visiting = new Set();
  const keyFor = (id) => {
    if (keys.has(id)) return keys.get(id);
    if (visiting.has(id)) throw new Error(`cycle in route trace frame graph at frame ${id}`);
    visiting.add(id);
    const f = byId.get(id);
    if (!f) throw new Error(`route trace references missing frame ${id}`);
    let key;
    if (f.parent < 0 || f.parent == null) key = 'root';
    else {
      const pk = keyFor(f.parent);
      const component = `${f.slot}:${OPNAME[f.op]}`;
      key = pk === 'root' ? component : `${pk}/${component}`;
    }
    visiting.delete(id);
    keys.set(id, key);
    return key;
  };
  for (const f of frames) keyFor(f.id);
  return keys;
}

export function scriptPathIndex(baseDir = join(repoRoot, 'extracted', 'vol')) {
  const files = findScripts(baseDir);
  const byPath = new Map();
  const byHash = new Map();
  const byBase = new Map();
  const scripts = [];
  for (const file of files) {
    const rel = relative(baseDir, file).replaceAll('\\', '/');
    const bytes = readFileSync(file);
    const hash = fnv1a64(bytes);
    const entry = { path: rel, file, hash, bytes: bytes.length };
    scripts.push(entry);
    byPath.set(rel, entry);
    byHash.set(hash, entry);
    const base = basename(rel);
    if (!byBase.has(base)) byBase.set(base, []);
    byBase.get(base).push(entry);
  }
  return { scripts, byPath, byHash, byBase };
}

export function resolveModuleScript(module, index) {
  if (module.hash && index.byHash.has(module.hash)) return index.byHash.get(module.hash).path;
  if (module.kind === 'string') return null;
  let p = String(module.path || '').replaceAll('\\', '/');
  p = p.replace(/^[A-Za-z0-9_]+:\/?/, '');
  const upper = p.toUpperCase();
  for (const prefix of ['/PSP_GAME/USRDIR/', 'PSP_GAME/USRDIR/', '/PSP_GAME/', 'PSP_GAME/']) {
    if (upper.startsWith(prefix)) {
      p = p.slice(prefix.length);
      break;
    }
  }
  p = p.replace(/^\/+/, '');
  for (const member of ['GT.VOL/', 'GT.VOL\\']) {
    if (p.startsWith(member)) p = p.slice(member.length);
  }
  if (index.byPath.has(p)) return p;
  const suffix = index.scripts.filter((s) => p.endsWith('/' + s.path) || s.path.endsWith('/' + p));
  if (suffix.length === 1) return suffix[0].path;
  const base = basename(p);
  const baseMatches = index.byBase.get(base) || [];
  if (baseMatches.length === 1) return baseMatches[0].path;
  return null;
}

function addHit(map, script, frame, pc) {
  const key = `${frame}\u0000${pc}`;
  let entry = map.get(script);
  if (!entry) {
    entry = { seen: new Set(), hits: [] };
    map.set(script, entry);
  }
  if (!entry.seen.has(key)) {
    entry.seen.add(key);
    entry.hits.push({ frame, pc });
    return true;
  }
  return false;
}

export function routeHitsByScript(trace, { baseDir = join(repoRoot, 'extracted', 'vol'), index = null } = {}) {
  const idx = index || scriptPathIndex(baseDir);
  const keys = frameKeyMap(trace);
  const moduleScript = new Map();
  const moduleRows = [];
  const unmatchedModules = [];
  for (const m of trace.modules) {
    const script = resolveModuleScript(m, idx);
    moduleScript.set(m.id, script);
    moduleRows.push({ id: m.id, script, kind: m.kind, path: m.path || null, hash: m.hash || null, bytes: m.bytes || 0 });
    if (!script) unmatchedModules.push(m);
  }
  const byId = new Map(trace.frames.map((f) => [f.id, f]));
  const byScript = new Map();
  let unmatchedFrames = 0;
  let unmatchedHits = 0;
  let routeHitCount = 0;
  let source = 'hits';
  let rawHits = Array.isArray(trace.hits) ? trace.hits : [];
  if (rawHits.length === 0 && Array.isArray(trace.events) && trace.events.length > 0) {
    source = 'events';
    const seen = new Set();
    rawHits = [];
    for (const ev of trace.events) {
      if (!Array.isArray(ev) || ev.length < 4) continue;
      const key = `${ev[1]}:${ev[2]}`;
      if (seen.has(key)) continue;
      seen.add(key);
      rawHits.push([ev[1], ev[2]]);
    }
  }
  for (const hit of rawHits) {
    if (!Array.isArray(hit) || hit.length < 2) continue;
    const frameId = hit[0];
    const pc = hit[1];
    const frame = byId.get(frameId);
    if (!frame) {
      unmatchedFrames++;
      continue;
    }
    const script = moduleScript.get(frame.module);
    if (!script || !keys.has(frameId)) {
      unmatchedHits++;
      continue;
    }
    if (addHit(byScript, script, keys.get(frameId), pc)) routeHitCount++;
  }
  const hitsByScript = {};
  for (const [script, entry] of byScript) hitsByScript[script] = entry.hits;
  return {
    hitsByScript,
    modules: moduleRows,
    unmatchedModules,
    unmatchedFrames,
    unmatchedHits,
    hitSource: source,
    rawHitCount: rawHits.length,
    uniqueHits: routeHitCount,
    frameKeys: keys,
  };
}

export function mergeHits(a, b) {
  const out = {};
  for (const src of [a, b]) {
    if (!src) continue;
    for (const [script, hits] of Object.entries(src)) {
      if (!Array.isArray(hits)) continue;
      const list = out[script] || (out[script] = []);
      const seen = new Set(list.map((h) => `${h.frame}\u0000${h.pc}`));
      for (const hit of hits) {
        const k = `${hit.frame}\u0000${hit.pc}`;
        if (!seen.has(k)) {
          seen.add(k);
          list.push(hit);
        }
      }
    }
  }
  return out;
}

export function routeCoverage(trace, { baseDir = join(repoRoot, 'extracted', 'vol'), mergeHitsData = null, gapsFile = join(here, 'coverage_gaps.json') } = {}) {
  const index = scriptPathIndex(baseDir);
  const mapped = routeHitsByScript(trace, { baseDir, index });
  const mergedHits = mergeHitsData ? mergeHits(mapped.hitsByScript, mergeHitsData) : null;
  const routeReport = reportScripts({ baseDir, gapsFile, hitsByScript: mapped.hitsByScript });
  const combinedReport = mergedHits ? reportScripts({ baseDir, gapsFile, hitsByScript: mergedHits }) : null;
  return {
    schemaVersion: 1,
    traceSummary: trace.summary || null,
    engine: trace.engine || trace.summary?.engine || null,
    modules: mapped.modules,
    unmatchedModules: mapped.unmatchedModules,
    unmatchedFrames: mapped.unmatchedFrames,
    unmatchedHits: mapped.unmatchedHits,
    hitSource: mapped.hitSource,
    rawHitCount: mapped.rawHitCount,
    uniqueHits: mapped.uniqueHits,
    hitsByScript: mapped.hitsByScript,
    report: routeReport,
    combinedReport,
  };
}

function main(argv) {
  let traceFile = null;
  let baseDir = join(repoRoot, 'extracted', 'vol');
  let gapsFile = join(here, 'coverage_gaps.json');
  let mergeFile = null;
  let outHits = null;
  let json = false;
  let gate = false;
  let routeOnlyLines = false;
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--trace') traceFile = resolve(argv[++i]);
    else if (a === '--base-dir') baseDir = resolve(argv[++i]);
    else if (a === '--gaps') gapsFile = resolve(argv[++i]);
    else if (a === '--merge') mergeFile = resolve(argv[++i]);
    else if (a === '--out-hits') outHits = resolve(argv[++i]);
    else if (a === '--json') json = true;
    else if (a === '--gate') gate = true;
    else if (a === '--route-only') routeOnlyLines = true;
    else if (a === '-h' || a === '--help') {
      console.log('usage: node tools/gtts/diff/route_trace.mjs --trace <route-trace.json> [--merge <hits.json>] [--out-hits <file>] [--json] [--gate] [--base-dir <dir>] [--gaps <file>]');
      return 0;
    } else if (!a.startsWith('--') && !traceFile) {
      traceFile = resolve(a);
    } else {
      throw new Error(`unexpected argument: ${a}`);
    }
  }
  if (!traceFile) throw new Error('missing --trace <route-trace.json>');
  const trace = loadRouteTrace(traceFile);
  const mergeHitsData = mergeFile ? JSON.parse(readFileSync(mergeFile, 'utf8')) : null;
  const result = routeCoverage(trace, { baseDir, mergeHitsData, gapsFile });
  if (outHits) {
    const out = mergeHitsData ? mergeHits(result.hitsByScript, mergeHitsData) : result.hitsByScript;
    writeFileSync(outHits, JSON.stringify(out) + '\n');
  }
  const report = result.report;
  const combined = result.combinedReport;
  const executed = Object.keys(result.hitsByScript).length;
  const summary = {
    schema: 'gtts-route-coverage-v1',
    engine: result.engine,
    traceSummary: result.traceSummary,
    traceModules: trace.modules.length,
    mappedModules: result.modules.filter((m) => m.script).length,
    unmatchedModules: result.unmatchedModules.length,
    unmatchedFrames: result.unmatchedFrames,
    unmatchedHits: result.unmatchedHits,
    hitSource: result.hitSource,
    rawHitCount: result.rawHitCount,
    uniqueHits: result.uniqueHits,
    scripts: report.summary.scripts,
    scriptsExecuted: executed,
    routeBlocksCovered: report.summary.blocksCovered,
    routeBlocks: report.summary.blocks,
    routeScriptsMeetingBar: report.summary.scriptsMeetingBar,
    routeGatePassed: report.summary.gatePassed,
    combinedBlocksCovered: combined ? combined.summary.blocksCovered : null,
    combinedScriptsMeetingBar: combined ? combined.summary.scriptsMeetingBar : null,
    combinedGatePassed: combined ? combined.summary.gatePassed : null,
  };
  if (json) {
    process.stdout.write(JSON.stringify({ summary, report, combinedReport: combined, modules: result.modules, unmatchedModules: result.unmatchedModules }, null, 2) + '\n');
  } else {
    for (const s of report.scripts) {
      if (routeOnlyLines && s.blocksCovered === 0) continue;
      console.log(`${s.path}\tblocks=${s.blocks}\tcovered=${s.blocksCovered}\tcoverage=${s.coveragePercent}%\tmeetsBar=${s.meetsBar}`);
    }
    console.log(`summary engine=${summary.engine} modules=${summary.traceModules} mappedModules=${summary.mappedModules} unmatchedModules=${summary.unmatchedModules} events=${result.traceSummary?.events ?? '?'} hits=${summary.uniqueHits} scripts=${summary.scripts} scriptsExecuted=${summary.scriptsExecuted} blocksCovered=${summary.routeBlocksCovered}/${summary.routeBlocks} scriptsMeetingBar=${summary.routeScriptsMeetingBar}/${summary.scripts} gatePassed=${summary.routeGatePassed}` +
      (combined ? ` combinedBlocksCovered=${summary.combinedBlocksCovered} combinedScriptsMeetingBar=${summary.combinedScriptsMeetingBar} combinedGatePassed=${summary.combinedGatePassed}` : ''));
  }
  return gate && !report.summary.gatePassed ? 1 : 0;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try {
    process.exitCode = main(process.argv.slice(2));
  } catch (err) {
    console.error(err.stack || String(err));
    process.exitCode = 2;
  }
}
