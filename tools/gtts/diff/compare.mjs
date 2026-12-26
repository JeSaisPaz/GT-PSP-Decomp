#!/usr/bin/env node
// Canonical differential comparator for gtts-trace-v1 traces.
// Compares observable VM state at event boundaries: stack/frame state, canonical
// object graphs (alias relation), ordered native calls with args/returns/mutations,
// errors/exceptions, thread state and final result. Addresses, wall time and
// allocation layout are never part of the trace and are never compared.
import { readFileSync } from 'node:fs';
import { resolve, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
export const HARNESS_VERSION_FILE = resolve(here, '..', '..', '..', 'work', 'gtts-diff', 'HARNESS_VERSION');
export const TRACE_FORMAT = 'gtts-trace-v1';

export const CLAUSES = Object.freeze([
  'schema',
  'meta',
  'event_sequence',
  'stack_frame',
  'objects_alias',
  'native_calls',
  'errors',
  'threads',
  'result',
]);

const MAX_MISMATCHES = 64;
const NUM_WIDTH = { int: 8, long: 16, ulong: 16, float: 8, double: 16 };
const NUM_MASK = { int: 0xffffffffn, long: 0xffffffffffffffffn, ulong: 0xffffffffffffffffn, float: 0xffffffffn, double: 0xffffffffffffffffn };

const has = (o, k) => Object.prototype.hasOwnProperty.call(o, k);
const isObj = (v) => v !== null && typeof v === 'object' && !Array.isArray(v);

function normalizeBits(kind, bits) {
  if (typeof bits !== 'string' || typeof kind !== 'string' || !has(NUM_WIDTH, kind)) return bits;
  let value;
  try {
    value = BigInt(bits);
  } catch {
    return bits;
  }
  const width = NUM_WIDTH[kind];
  const mask = NUM_MASK[kind];
  const hex = (value & mask).toString(16).padStart(width, '0');
  return '0x' + hex;
}

export function traceSchemaErrors(trace) {
  const errors = [];
  if (!isObj(trace)) return ['trace must be an object'];
  if (trace.traceFormat !== TRACE_FORMAT) errors.push(`traceFormat must be ${TRACE_FORMAT}`);
  if (typeof trace.harnessVersion !== 'string') errors.push('harnessVersion must be a string');
  if (!['gtts', 'readable', 'recompiled'].includes(trace.engine)) errors.push('engine must be gtts|readable|recompiled');
  if (typeof trace.adhoc_vm !== 'string') errors.push('adhoc_vm must be a string');
  if (!isObj(trace.module) || typeof trace.module.path !== 'string' || !/^[0-9a-f]{64}$/.test(trace.module.sha256 || '')) {
    errors.push('module must be {path, sha256}');
  }
  if (!isObj(trace.entry) || typeof trace.entry.name !== 'string') errors.push('entry must be {name,...}');
  if (!isObj(trace.inputs) || !Array.isArray(trace.inputs.args)) errors.push('inputs.args must be an array');
  if (!Array.isArray(trace.events)) errors.push('events must be an array');
  if (!isObj(trace.result) || typeof trace.result.ok !== 'boolean') errors.push('result.ok must be a boolean');
  if (errors.length) return errors;
  const checkValue = (v, path) => {
    if (!isObj(v)) return errors.push(`${path}: value must be an object`);
    if (['nil', 'void', 'undef'].includes(v.t)) return;
    if (v.t === 'bool' && typeof v.v === 'boolean') return;
    if (v.t === 'num') {
      if (!has(NUM_WIDTH, v.kind)) errors.push(`${path}: bad number kind ${v.kind}`);
      else if (typeof v.bits !== 'string' || !/^0x[0-9a-f]{1,16}$/.test(v.bits)) errors.push(`${path}: bad numeric bits`);
      return;
    }
    if ((v.t === 'string' || v.t === 'symbol') && typeof v.v === 'string') return;
    if (v.t === 'ref' && typeof v.id === 'string' && /^o[0-9A-Za-z]+$/.test(v.id)) return;
    if (v.t === 'weak' && typeof v.id === 'string' && typeof v.live === 'boolean') return;
    errors.push(`${path}: invalid value`);
  };
  trace.inputs.args.forEach((v, i) => checkValue(v, `inputs.args[${i}]`));
  if (trace.result.value != null) checkValue(trace.result.value, 'result.value');
  const checkError = (e, path) => {
    if (e == null) return;
    if (!isObj(e) || !(typeof e.code === 'string' || Number.isInteger(e.code)) || typeof e.message !== 'string' || typeof e.caught !== 'boolean') {
      errors.push(`${path}: error must be {code,message,caught,...}`);
      return;
    }
    if (has(e, 'errorClass') && !['vm_error', 'eboot_assert_fault', 'host_error', 'exception'].includes(e.errorClass)) {
      errors.push(`${path}.errorClass invalid`);
    }
    if (has(e, 'assert') && typeof e.assert !== 'string') errors.push(`${path}.assert must be a string`);
  };
  checkError(trace.result.error, 'result');
  trace.events.forEach((ev, i) => {
    if (!isObj(ev)) return errors.push(`events[${i}] must be an object`);
    if (!Number.isInteger(ev.seq)) errors.push(`events[${i}].seq must be an integer`);
    if (!['state', 'native_call', 'error', 'exception', 'thread', 'boundary', 'instruction'].includes(ev.kind)) {
      errors.push(`events[${i}].kind invalid`);
    }
    if (ev.frames) ev.frames.forEach((fr, j) => {
      if (!isObj(fr) || typeof fr.frameId !== 'string' || !Number.isInteger(fr.pc)) errors.push(`events[${i}].frames[${j}] invalid`);
      for (const k of ['stack', 'locals', 'captured', 'scope']) {
        if (fr && fr[k]) fr[k].forEach((v, x) => checkValue(v, `events[${i}].frames[${j}].${k}[${x}]`));
      }
    });
    if (ev.nativeCalls) ev.nativeCalls.forEach((c, j) => {
      if (!isObj(c) || typeof c.id !== 'string' || !Number.isInteger(c.argc) || !Array.isArray(c.args)) {
        errors.push(`events[${i}].nativeCalls[${j}] invalid`);
        return;
      }
      c.args.forEach((v, x) => checkValue(v, `events[${i}].nativeCalls[${j}].args[${x}]`));
      if (c.out != null) checkValue(c.out, `events[${i}].nativeCalls[${j}].out`);
      if (c.ret != null) checkValue(c.ret, `events[${i}].nativeCalls[${j}].ret`);
    });
    checkError(ev.error, `events[${i}]`);
  });
  return errors;
}

function canonicalValue(v, ctx) {
  if (!isObj(v)) return v;
  if (v.t === 'num') {
    return { t: 'num', kind: v.kind, bits: normalizeBits(v.kind, v.bits) };
  }
  if (v.t === 'ref') {
    return { t: 'ref', id: ctx.ensureRef(v.id) };
  }
  if (v.t === 'weak') {
    return { t: 'weak', id: ctx.ensureRef(v.id), live: Boolean(v.live) };
  }
  if (v.t === 'string' || v.t === 'symbol') return { t: v.t, v: v.v };
  if (v.t === 'bool') return { t: 'bool', v: Boolean(v.v) };
  return { t: v.t };
}

function keySortString(k) {
  if (k && typeof k === 'object') {
    if (k.t === 'string' || k.t === 'symbol') return `${k.t}:${k.v}`;
    if (k.t === 'num') return `num:${k.kind}:${k.bits}`;
    if (k.t === 'ref') return `ref:${k.id}`;
    return JSON.stringify(k);
  }
  return JSON.stringify(k);
}

function canonicalizeNode(node, ctx) {
  const out = { type: typeof node?.type === 'string' ? node.type : 'other' };
  if (!isObj(node)) return out;
  if (Array.isArray(node.items) && node.items.length) out.items = node.items.map((x) => canonicalValue(x, ctx));
  if (Array.isArray(node.entries) && node.entries.length) {
    out.entries = node.entries
      .map((e) => ({ key: canonicalValue(e.key, ctx), value: canonicalValue(e.value, ctx) }))
      .sort((a, b) => keySortString(a.key).localeCompare(keySortString(b.key)));
  }
  if (isObj(node.fields) && Object.keys(node.fields).length) {
    const fields = {};
    for (const k of Object.keys(node.fields).sort()) fields[k] = canonicalValue(node.fields[k], ctx);
    out.fields = fields;
  }
  if (has(node, 'string')) out.string = node.string;
  if (has(node, 'symbol')) out.symbol = node.symbol;
  if (has(node, 'code')) out.code = node.code;
  if (has(node, 'name')) out.name = node.name;
  if (has(node, 'nativeId')) out.nativeId = node.nativeId;
  if (has(node, 'target')) out.target = canonicalValue(node.target, ctx);
  if (has(node, 'live')) out.live = Boolean(node.live);
  return out;
}

// Build canonical object snapshots per event using global canonical ids. The global
// context holds localId -> canonicalId and localId -> localId collisions across
// events are per-event; engine ids are only required to be consistent within a trace.
function canonicalizeError(err) {
  if (err == null) return null;
  const code = err.code;
  const errorClass = err.errorClass ?? (code === 'EBOOT_ASSERT' ? 'eboot_assert_fault' : 'vm_error');
  const assertName = err.assert ?? (code === 'EBOOT_ASSERT' ? err.message : null);
  return {
    code,
    message: err.message,
    errorClass,
    assert: assertName,
    pc: err.pc ?? null,
    line: err.line ?? null,
    frame: err.frame ?? null,
    caught: Boolean(err.caught),
    catchPc: err.catchPc ?? null,
    threadId: err.threadId ?? null,
  };
}

function canonicalizeNativeCall(call, ctx) {
  return {
    id: call.id,
    fn: call.fn ?? null,
    argc: call.argc,
    args: (call.args || []).map((v) => canonicalValue(v, ctx)),
    out: call.out == null ? null : canonicalValue(call.out, ctx),
    ret: call.ret == null ? null : canonicalValue(call.ret, ctx),
    mutated: (call.mutated || [])
      .map((m) => ({ path: m.path, value: canonicalValue(m.value, ctx) }))
      .sort((a, b) => String(a.path).localeCompare(String(b.path))),
    framePointer: Boolean(call.framePointer),
    nested: Boolean(call.nested),
    error: canonicalizeError(call.error),
  };
}

function canonicalizeFrame(fr, ctx) {
  return {
    frameId: fr.frameId,
    name: fr.name ?? null,
    pc: fr.pc,
    basePc: fr.basePc ?? null,
    resultSlot: fr.resultSlot ?? null,
    stack: (fr.stack || []).map((v) => canonicalValue(v, ctx)),
    locals: (fr.locals || []).map((v) => canonicalValue(v, ctx)),
    captured: (fr.captured || []).map((v) => canonicalValue(v, ctx)),
    scope: (fr.scope || []).map((v) => canonicalValue(v, ctx)),
  };
}

function canonicalizeThread(th, ctx) {
  if (th == null) return null;
  return {
    id: th.id ?? null,
    state: th.state,
    pc: th.pc ?? null,
    line: th.line ?? null,
    callDepth: th.callDepth ?? null,
    basePc: th.basePc ?? null,
    resultSlot: th.resultSlot ?? null,
    exception: th.exception == null ? null : canonicalValue(th.exception, ctx),
  };
}

function makeGlobalCanonicalizer() {
  const idMap = new Map(); // engine-local id -> canonical id (assigned by first observable encounter)
  let next = 1;
  const mapLocal = (localId) => {
    if (!idMap.has(localId)) idMap.set(localId, 'c' + next++);
    return idMap.get(localId);
  };
  const ctxFor = (objects, sink) => {
    const ctx = {
      canonObjects: sink,
      ensureRef(localId) {
        const cid = mapLocal(localId);
        if (!has(sink, cid)) {
          const node = objects ? objects[localId] : null;
          sink[cid] = node ? { type: typeof node.type === 'string' ? node.type : 'other' } : { type: 'missing' };
          if (node) {
            sink[cid] = canonicalizeNode(node, ctx);
          }
        }
        return cid;
      },
    };
    return ctx;
  };
  return { ctxFor, idMap };
}

function canonicalizeEvent2(ev, canon) {
  const sink = {};
  const ctx = canon.ctxFor(ev.objects || {}, sink);
  const out = {
    kind: ev.kind,
    boundary: ev.boundary ?? null,
    thread: canonicalizeThread(ev.thread, ctx),
    frames: (ev.frames || []).map((fr) => canonicalizeFrame(fr, ctx)),
    roots: ev.roots
      ? {
          globals: canonicalValue(ev.roots.globals, ctx),
          thread: ev.roots.thread == null ? null : canonicalValue(ev.roots.thread, ctx),
          stacks: (ev.roots.stacks || []).map((v) => canonicalValue(v, ctx)),
        }
      : null,
    nativeCalls: (ev.nativeCalls || []).map((c) => canonicalizeNativeCall(c, ctx)),
    error: canonicalizeError(ev.error),
  };
  out.objects = sink;
  return out;
}

export function canonicalizeTrace(trace) {
  const canon = makeGlobalCanonicalizer();
  const events = trace.events.map((ev) => canonicalizeEvent2(ev, canon));
  const ctx = canon.ctxFor({}, {});
  return {
    traceFormat: trace.traceFormat,
    harnessVersion: trace.harnessVersion,
    engine: trace.engine,
    adhoc_vm: trace.adhoc_vm,
    module: { path: trace.module.path, sha256: trace.module.sha256 },
    entry: { frame: trace.entry.frame ?? null, name: trace.entry.name },
    inputs: {
      args: (trace.inputs.args || []).map((v) => canonicalValue(v, ctx)),
      nativeFixture: trace.inputs.nativeFixture ?? null,
      nativeFixtureSha256: trace.inputs.nativeFixtureSha256 ?? null,
    },
    events,
    result: {
      ok: trace.result.ok,
      value: trace.result.value == null ? null : canonicalValue(trace.result.value, ctx),
      error: canonicalizeError(trace.result.error),
    },
  };
}

class DiffCollector {
  constructor() {
    this.mismatches = [];
    this.clauses = new Set();
  }
  add(clause, path, expected, actual) {
    if (this.mismatches.length >= MAX_MISMATCHES) return;
    this.clauses.add(clause);
    this.mismatches.push({ clause, path, expected, actual });
  }
  value(path, expected, actual, clause) {
    if (expected === actual) return;
    const isComposite = (v) => v !== null && typeof v === 'object';
    if (isComposite(expected) && isComposite(actual)) {
      const refLike = (v) => isComposite(v) && !Array.isArray(v) && (v.t === 'ref' || v.t === 'weak');
      if (refLike(expected) || refLike(actual)) {
        if (expected.t !== actual.t) {
          this.add(clause, path, expected, actual);
          return;
        }
        if (expected.id !== actual.id || Boolean(expected.live) !== Boolean(actual.live)) {
          this.add(clause === 'errors' ? 'errors' : 'objects_alias', path, expected, actual);
        }
        return;
      }
      if (Array.isArray(expected) !== Array.isArray(actual)) {
        this.add(clause, path, expected, actual);
        return;
      }
      const keys = new Set([...Object.keys(expected), ...Object.keys(actual)]);
      for (const k of [...keys].sort()) {
        const p = `${path}.${k}`;
        if (!has(expected, k) || !has(actual, k)) {
          const e = has(expected, k) ? expected[k] : null;
          const a = has(actual, k) ? actual[k] : null;
          this.add(clause, p, e, a);
        } else {
          const childClause = k === 'error' && clause !== 'meta' ? 'errors' : clause;
          this.value(p, expected[k], actual[k], childClause);
        }
      }
      return;
    }
    this.add(clause, path, expected ?? null, actual ?? null);
  }
  compareThread(path, expected, actual) {
    if (expected === actual) return;
    if (!isObj(expected) || !isObj(actual)) {
      this.add('threads', path, expected ?? null, actual ?? null);
      return;
    }
    const keys = new Set([...Object.keys(expected), ...Object.keys(actual)]);
    for (const k of [...keys].sort()) {
      const p = `${path}.${k}`;
      const childClause = k === 'exception' ? 'errors' : 'threads';
      this.value(p, expected[k] ?? null, actual[k] ?? null, childClause);
    }
  }
}

function compareCanonicalEvents(eventsExpected, eventsActual, diff) {
  if (eventsExpected.length !== eventsActual.length) {
    diff.add('event_sequence', 'events.length', eventsExpected.length, eventsActual.length);
  }
  const n = Math.min(eventsExpected.length, eventsActual.length);
  for (let i = 0; i < n; i++) {
    const e = eventsExpected[i];
    const a = eventsActual[i];
    const p = `events[${i}]`;
    if (e.kind !== a.kind) {
      diff.add('event_sequence', `${p}.kind`, e.kind, a.kind);
      continue;
    }
    if (e.boundary !== a.boundary) {
      diff.add('event_sequence', `${p}.boundary`, e.boundary, a.boundary);
      continue;
    }
    if (JSON.stringify(e.frames) !== JSON.stringify(a.frames)) {
      diff.value(`${p}.frames`, e.frames, a.frames, 'stack_frame');
    }
    if (JSON.stringify(e.roots) !== JSON.stringify(a.roots)) {
      diff.value(`${p}.roots`, e.roots, a.roots, 'stack_frame');
    }
    if (JSON.stringify(e.thread) !== JSON.stringify(a.thread)) {
      diff.compareThread(`${p}.thread`, e.thread, a.thread);
    }
    if (JSON.stringify(e.nativeCalls) !== JSON.stringify(a.nativeCalls)) {
      diff.value(`${p}.nativeCalls`, e.nativeCalls, a.nativeCalls, 'native_calls');
    }
    if (JSON.stringify(e.error) !== JSON.stringify(a.error)) {
      diff.value(`${p}.error`, e.error, a.error, 'errors');
    }
    if (JSON.stringify(e.objects) !== JSON.stringify(a.objects)) {
      diff.value(`${p}.objects`, e.objects, a.objects, 'objects_alias');
    }
  }
}

export function compareTraces(traceA, traceB, { ignoreMeta = false } = {}) {
  const diff = new DiffCollector();
  const errorsA = traceSchemaErrors(traceA);
  const errorsB = traceSchemaErrors(traceB);
  if (errorsA.length) diff.add('schema', 'traceA', [], errorsA);
  if (errorsB.length) diff.add('schema', 'traceB', [], errorsB);
  if (errorsA.length || errorsB.length) {
    return {
      verdict: 'FAIL',
      traceFormat: TRACE_FORMAT,
      clauses: [...diff.clauses],
      mismatchCount: diff.mismatches.length,
      mismatches: diff.mismatches,
      events: 0,
    };
  }
  const a = canonicalizeTrace(traceA);
  const b = canonicalizeTrace(traceB);
  if (!ignoreMeta) {
    if (a.traceFormat !== b.traceFormat) diff.add('meta', 'traceFormat', a.traceFormat, b.traceFormat);
    if (a.harnessVersion !== b.harnessVersion) diff.add('meta', 'harnessVersion', a.harnessVersion, b.harnessVersion);
    if (a.module.path !== b.module.path) diff.add('meta', 'module.path', a.module.path, b.module.path);
    if (a.module.sha256 !== b.module.sha256) diff.add('meta', 'module.sha256', a.module.sha256, b.module.sha256);
    if (a.entry.name !== b.entry.name) diff.add('meta', 'entry.name', a.entry.name, b.entry.name);
    if (a.entry.frame !== b.entry.frame) diff.add('meta', 'entry.frame', a.entry.frame, b.entry.frame);
    if (JSON.stringify(a.inputs) !== JSON.stringify(b.inputs)) {
      diff.value('inputs', a.inputs, b.inputs, 'meta');
    }
  }
  compareCanonicalEvents(a.events, b.events, diff);
  if (JSON.stringify(a.result) !== JSON.stringify(b.result)) {
    if (a.result.ok !== b.result.ok) diff.add('result', 'result.ok', a.result.ok, b.result.ok);
    if (JSON.stringify(a.result.value) !== JSON.stringify(b.result.value)) {
      diff.value('result.value', a.result.value, b.result.value, 'result');
    }
    if (JSON.stringify(a.result.error) !== JSON.stringify(b.result.error)) {
      diff.value('result.error', a.result.error, b.result.error, 'errors');
    }
  }
  // De-duplicate mismatches by clause+path (frames/objects blocks can emit duplicates).
  const seen = new Set();
  const mismatches = [];
  for (const m of diff.mismatches) {
    const k = `${m.clause}\u0000${m.path}`;
    if (seen.has(k)) continue;
    seen.add(k);
    mismatches.push(m);
  }
  const clauses = [...new Set(mismatches.map((m) => m.clause))].sort();
  return {
    verdict: mismatches.length === 0 ? 'PASS' : 'FAIL',
    traceFormat: TRACE_FORMAT,
    clauses,
    mismatchCount: mismatches.length,
    mismatches: mismatches.slice(0, MAX_MISMATCHES),
    events: a.events.length,
  };
}

function main(argv) {
  const args = [];
  let json = false;
  let ignoreMeta = false;
  for (const a of argv) {
    if (a === '--json') json = true;
    else if (a === '--ignore-meta') ignoreMeta = true;
    else if (a === '-h' || a === '--help') {
      console.log('usage: node tools/gtts/diff/compare.mjs <traceA.json> <traceB.json> [--json] [--ignore-meta]');
      return 0;
    } else args.push(a);
  }
  if (args.length !== 2) {
    console.error('usage: node tools/gtts/diff/compare.mjs <traceA.json> <traceB.json> [--json]');
    return 2;
  }
  let a, b;
  try {
    a = JSON.parse(readFileSync(resolve(args[0]), 'utf8'));
    b = JSON.parse(readFileSync(resolve(args[1]), 'utf8'));
  } catch (err) {
    console.error('failed to read trace: ' + err.message);
    return 2;
  }
  const result = compareTraces(a, b, { ignoreMeta });
  if (json) process.stdout.write(JSON.stringify(result, null, 2) + '\n');
  else {
    console.log(`${result.verdict} events=${result.events} mismatches=${result.mismatchCount} clauses=${result.clauses.join(',') || '-'}`);
    for (const m of result.mismatches.slice(0, 10)) {
      console.log(`  ${m.clause} ${m.path}: expected=${JSON.stringify(m.expected)} actual=${JSON.stringify(m.actual)}`);
    }
  }
  return result.verdict === 'PASS' ? 0 : 1;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try {
    process.exitCode = main(process.argv.slice(2));
  } catch (err) {
    console.error(err.stack || String(err));
    process.exitCode = 2;
  }
}
