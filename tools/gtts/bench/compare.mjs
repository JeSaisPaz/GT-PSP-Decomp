#!/usr/bin/env node
// G5 gtts-vs-readable wall-time comparison report.
//
// With no arguments, runs the canonical workloads on gtts and looks for a
// readable baseline (--readable FILE, GTTS_READABLE_BENCH, or
// work/gtts-bench/readable.json). If the readable engine is not available yet
// (G3 pending), it still emits a valid comparison report marked
// "awaiting_readable_engine" rather than inventing readable timings.
import fs from 'node:fs';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const REPO_ROOT = path.resolve(SCRIPT_DIR, '../../..');

function fail(msg) {
  console.error(`compare: ${msg}`);
  process.exit(1);
}

function parseArgs(argv) {
  const opts = {
    gtts: null,
    readable: null,
    binary: process.env.GTTS_VM_BENCH || path.join(REPO_ROOT, 'rust/target/debug/gtts_vm_bench'),
    readable_binary: null,
    iters: null,
    out: null,
    text: false,
  };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--gtts') opts.gtts = path.resolve(argv[++i]);
    else if (a === '--readable') opts.readable = path.resolve(argv[++i]);
    else if (a === '--binary') opts.binary = argv[++i];
    else if (a === '--readable-binary') opts.readable_binary = path.resolve(argv[++i]);
    else if (a === '--iters') opts.iters = Number.parseInt(argv[++i], 10);
    else if (a === '--out') opts.out = path.resolve(argv[++i]);
    else if (a === '--text') opts.text = true;
    else if (a === '--help' || a === '-h') {
      console.log('usage: compare.mjs [--gtts FILE] [--readable FILE] [--readable-binary PATH] [--iters N] [--binary PATH] [--text] [--out PATH]');
      process.exit(0);
    } else fail(`unknown argument ${a}`);
  }
  return opts;
}

function flattenResults(value, out = []) {
  if (Array.isArray(value)) {
    for (const item of value) flattenResults(item, out);
  } else if (value && typeof value === 'object') {
    if (value.schema === 'gtts-bench-v1') out.push(value);
    else if (Array.isArray(value.results)) for (const item of value.results) flattenResults(item, out);
    else if (Array.isArray(value.workloads)) {
      for (const item of value.workloads) {
        if (item && item.schema === 'gtts-bench-v1') out.push(item);
        else if (item && item.result) flattenResults(item.result, out);
      }
    }
  }
  return out;
}

function readJsonFile(file, label) {
  if (!fs.existsSync(file)) fail(`${label} file not found: ${file}`);
  try {
    return JSON.parse(fs.readFileSync(file, 'utf8'));
  } catch (err) {
    fail(`${label} JSON parse failed (${file}): ${err.message}`);
  }
}

function runCanonicalGtts(opts) {
  if (!fs.existsSync(opts.binary)) fail(`gtts_vm_bench not found at ${opts.binary}`);
  const canonical = JSON.parse(fs.readFileSync(path.join(SCRIPT_DIR, 'canonical.json'), 'utf8'));
  const results = [];
  for (const workload of canonical.workloads) {
    const iters = opts.iters ?? workload.iters;
    const proc = spawnSync(
      opts.binary,
      [path.join(REPO_ROOT, workload.fixture), '--fn', workload.fn, '--iters', String(iters), '--warmup', String(workload.warmup), '--json'],
      { cwd: REPO_ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 },
    );
    if (proc.status !== 0) fail(`gtts benchmark failed for ${workload.name}: ${proc.stderr || proc.stdout}`);
    results.push(JSON.parse(proc.stdout));
  }
  return results;
}

function runCanonicalReadable(opts) {
  const bin = opts.readable_binary || process.env.GT_ADHOC_BENCH || path.join(REPO_ROOT, 'build/runtime/gt_adhoc_bench');
  if (!fs.existsSync(bin)) fail(`readable benchmark binary not found at ${bin}`);
  const canonical = JSON.parse(fs.readFileSync(path.join(SCRIPT_DIR, 'canonical.json'), 'utf8'));
  const results = [];
  for (const workload of canonical.workloads) {
    const iters = opts.iters ?? workload.iters;
    const proc = spawnSync(
      bin,
      [path.join(REPO_ROOT, workload.fixture), '--vm', 'readable', '--fn', workload.fn, '--iters', String(iters), '--warmup', String(workload.warmup), '--json'],
      { cwd: REPO_ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 },
    );
    if (proc.status !== 0) fail(`readable benchmark failed for ${workload.name}: ${proc.stderr || proc.stdout}`);
    results.push(JSON.parse(proc.stdout));
  }
  return results;
}

function resultKey(result) {
  return `${path.basename(result.module?.path || 'unknown', '.adc')}#${result.function || 'root'}`;
}

function round(x, digits = 6) {
  if (x === null || x === undefined || !Number.isFinite(x)) return null;
  const p = 10 ** digits;
  return Math.round(x * p) / p;
}

function summarize(result) {
  return {
    engine: result.engine,
    function: result.function,
    module_hash: result.module?.hash || null,
    host: result.host || null,
    counts: result.counts || null,
    timing_us: {
      min: round(result.timing_us.min),
      mean: round(result.timing_us.mean),
      p50: round(result.timing_us.p50),
      p95: round(result.timing_us.p95),
      p99: round(result.timing_us.p99),
    },
  };
}

function main() {
  const opts = parseArgs(process.argv.slice(2));
  let gttsResults;
  if (opts.gtts) {
    gttsResults = flattenResults(readJsonFile(opts.gtts, 'gtts'));
  } else {
    gttsResults = runCanonicalGtts(opts);
  }
  if (gttsResults.length === 0) fail('no gtts results');

  const envReadable = process.env.GTTS_READABLE_BENCH;
  const defaultReadableFile = path.join(REPO_ROOT, 'work/gtts-bench/readable.json');
  const readableFile = opts.readable || envReadable || defaultReadableFile;
  let readableResults = [];
  let readableSource = null;
  if (fs.existsSync(readableFile)) {
    readableResults = flattenResults(readJsonFile(readableFile, 'readable'));
    readableSource = path.relative(REPO_ROOT, readableFile);
  } else if (opts.readable) {
    fail(`readable file not found: ${readableFile}`);
  } else {
    const defaultBin = path.join(REPO_ROOT, 'build/runtime/gt_adhoc_bench');
    const useBinary = opts.readable_binary || process.env.GT_ADHOC_BENCH || (!envReadable && fs.existsSync(defaultBin));
    if (useBinary) {
      readableResults = runCanonicalReadable(opts);
      readableSource = 'canonical-run';
    }
  }

  const readableByKey = new Map();
  for (const r of readableResults) {
    if (r.engine !== 'readable') fail(`readable input contains engine ${r.engine}`);
    if (r.counts !== null && r.counts !== undefined) {
      fail(`readable result ${resultKey(r)} must have counts null/absent (no counters in rewrite/adhoc)`);
    }
    readableByKey.set(resultKey(r), r);
  }

  const comparisons = [];
  const matchedKeys = new Set();
  let anySlower = false;
  let anyFaster = false;
  for (const g of gttsResults) {
    if (g.engine !== 'gtts') fail(`gtts input contains engine ${g.engine}`);
    const key = resultKey(g);
    const r = readableByKey.get(key) || null;
    let comparison = null;
    if (r) {
      matchedKeys.add(key);
      const gttsP50 = g.timing_us.p50;
      const readableP50 = r.timing_us.p50;
      const ratio = readableP50 > 0 ? gttsP50 / readableP50 : null;
      const readableP95 = r.timing_us.p95;
      let verdict = 'unknown';
      if (ratio !== null) {
        if (ratio < 0.95) {
          verdict = 'faster';
          anyFaster = true;
        } else if (ratio <= 1.05 || gttsP50 <= readableP95) {
          verdict = 'within_noise';
        } else {
          verdict = 'slower';
          anySlower = true;
        }
      }
      comparison = {
        key,
        gtts_p50_us: round(gttsP50),
        readable_p50_us: round(readableP50),
        delta_us: round(gttsP50 - readableP50),
        ratio: round(ratio),
        verdict,
      };
    }
    comparisons.push({
      key,
      gtts: summarize(g),
      readable: r ? summarize(r) : null,
      comparison,
    });
  }
  const unmatchedReadable = [...readableByKey.keys()].filter((k) => !matchedKeys.has(k));
  const matched = comparisons.filter((c) => c.comparison);

  let status;
  let aggregate = null;
  if (readableResults.length === 0) {
    status = 'awaiting_readable_engine';
  } else if (matched.length === 0) {
    status = 'no_matching_workloads';
  } else {
    status = 'compared';
    const ratios = matched.map((c) => c.comparison.ratio).filter((r) => r !== null && r > 0);
    const geoRatio =
      ratios.length > 0 ? Math.exp(ratios.reduce((sum, r) => sum + Math.log(r), 0) / ratios.length) : null;
    const sumGtts = matched.reduce((sum, c) => sum + c.comparison.gtts_p50_us, 0);
    const sumReadable = matched.reduce((sum, c) => sum + c.comparison.readable_p50_us, 0);
    aggregate = {
      matched_workloads: matched.length,
      geometric_mean_ratio: round(geoRatio),
      total_p50_ratio: sumReadable > 0 ? round(sumGtts / sumReadable) : null,
      any_faster: anyFaster,
      any_slower: anySlower,
      verdict: anySlower ? 'regression' : 'ok',
      initial_target: 'gtts-vm no slower than readable within noise on every canonical workload; measured aggregate improvement on hot script hooks',
    };
  }

  const report = {
    schema: 'gtts-bench-compare-v1',
    status,
    readable_engine_available: readableResults.length > 0,
    source: {
      gtts: opts.gtts ? path.relative(REPO_ROOT, opts.gtts) : 'canonical-run',
      readable: readableResults.length > 0 ? readableSource : null,
      readable_lookup: path.relative(REPO_ROOT, readableFile),
    },
    workloads: comparisons,
    unmatched_readable: unmatchedReadable,
    aggregate,
  };
  const text = opts.text ? renderText(report) : `${JSON.stringify(report, null, 2)}\n`;
  if (opts.out) fs.writeFileSync(opts.out, text);
  process.stdout.write(text);
}

function renderText(report) {
  const lines = [`GTTS bench compare: status=${report.status}`];
  for (const w of report.workloads) {
    const g = w.gtts.timing_us.p50;
    const r = w.readable ? w.readable.timing_us.p50 : null;
    const c = w.comparison ? `ratio=${w.comparison.ratio} verdict=${w.comparison.verdict}` : 'readable=unavailable';
    lines.push(`${w.key.padEnd(40)} gtts_p50=${String(g).padStart(9)}us readable_p50=${String(r ?? '-').padStart(9)}us ${c}`);
  }
  if (report.aggregate) {
    lines.push(
      `aggregate: matched=${report.aggregate.matched_workloads} geo_ratio=${report.aggregate.geometric_mean_ratio} verdict=${report.aggregate.verdict}`,
    );
  }
  return `${lines.join('\n')}\n`;
}

main();
