#!/usr/bin/env node
// G5 bench tool selftest: canonical fixture execution, deterministic counts,
// gtts-bench-v1 required fields, cost model, report budget classification and
// compare.mjs (gtts vs readable and missing-readable status).
import fs from 'node:fs';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const BENCH_DIR = path.resolve(SCRIPT_DIR, '..');
const REPO_ROOT = path.resolve(SCRIPT_DIR, '../../../..');
const BINARY = process.env.GTTS_VM_BENCH || path.join(REPO_ROOT, 'rust/target/debug/gtts_vm_bench');
const TMP_DIR = path.join(REPO_ROOT, 'work/gtts-bench/selftest');
const REQUIRED_TOP = ['schema', 'engine', 'module', 'function', 'iters', 'warmup', 'host', 'counts', 'deterministic', 'timing_us', 'cost'];

let checks = 0;
const failures = [];
function check(cond, msg) {
  checks++;
  if (!cond) failures.push(msg);
}
function fail(msg) {
  console.error(`bench selftest: ${msg}`);
  process.exit(1);
}

function runNode(script, args, env = process.env) {
  const proc = spawnSync(process.execPath, [script, ...args], { cwd: REPO_ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024, env });
  if (proc.status !== 0) fail(`${path.basename(script)} exited ${proc.status}: ${proc.stderr || proc.stdout}`);
  return proc.stdout;
}

function runBench(workload, iters = 5) {
  const proc = spawnSync(BINARY, [
    path.join(REPO_ROOT, workload.fixture),
    '--fn', workload.fn,
    '--iters', String(iters),
    '--warmup', '1',
    '--json',
  ], { cwd: REPO_ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 });
  if (proc.status !== 0) fail(`benchmark ${workload.name} exited ${proc.status}: ${proc.stderr || proc.stdout}`);
  return JSON.parse(proc.stdout);
}

function validateBenchShape(result, label) {
  check(result.schema === 'gtts-bench-v1', `${label}: schema`);
  check(['gtts', 'readable', 'recompiled'].includes(result.engine), `${label}: engine`);
  for (const key of REQUIRED_TOP) check(key in result, `${label}: missing ${key}`);
  check(result.module && typeof result.module.path === 'string' && typeof result.module.hash === 'string', `${label}: module`);
  check(typeof result.function === 'string' && result.function.length > 0, `${label}: function`);
  check(Number.isInteger(result.iters) && result.iters >= 1, `${label}: iters`);
  check(Number.isInteger(result.warmup) && result.warmup >= 0, `${label}: warmup`);
  check(result.host && typeof result.host.os === 'string' && typeof result.host.build_profile === 'string', `${label}: host`);
  const t = result.timing_us;
  check(t && ['min', 'mean', 'p50', 'p95', 'p99'].every((k) => typeof t[k] === 'number') && Array.isArray(t.samples), `${label}: timing_us`);
  check(t.min <= t.p50 && t.p50 <= t.p95 && t.p95 <= t.p99, `${label}: percentile ordering`);
  check(typeof result.deterministic === 'boolean', `${label}: deterministic`);
  if (result.engine === 'gtts') {
    check(result.counts && ['instructions', 'steps', 'native_calls', 'allocations'].every((k) => Number.isInteger(result.counts[k]) && result.counts[k] >= 0), `${label}: gtts counts`);
    check(result.diagnostics && ['calls', 'binary_ops', 'attr_ops', 'string_bytes'].every((k) => Number.isInteger(result.diagnostics[k]) && result.diagnostics[k] >= 0), `${label}: gtts diagnostics`);
    check(result.result && typeof result.result.type === 'string', `${label}: gtts result`);
  } else if (result.engine === 'readable') {
    check(result.counts === null || result.counts === undefined, `${label}: readable counts must be null/absent`);
  }
  if (result.cost !== null) {
    check(typeof result.cost.estimated_us === 'number', `${label}: cost estimated_us`);
    check(result.cost.native_body_included === false, `${label}: native_body_included false`);
  }
}

if (!fs.existsSync(BINARY)) {
  const build = spawnSync('cargo', ['build', '--manifest-path', path.join(REPO_ROOT, 'rust/Cargo.toml'), '-p', 'gtts-vm', '--bin', 'gtts_vm_bench', '--target-dir', path.join(REPO_ROOT, 'rust/target')], { cwd: REPO_ROOT, encoding: 'utf8' });
  if (build.status !== 0) fail(`cannot build gtts_vm_bench: ${build.stderr}`);
}

const canonical = JSON.parse(fs.readFileSync(path.join(BENCH_DIR, 'canonical.json'), 'utf8'));
const schema = JSON.parse(fs.readFileSync(path.join(BENCH_DIR, 'schema.json'), 'utf8'));
check(schema.$schema === 'https://json-schema.org/draft/2020-12/schema', 'schema $schema');
check(canonical.workloads.length === 8, 'canonical workload count');
const categories = new Set(canonical.workloads.map((w) => w.category));
for (const required of ['callback', 'arithmetic_branch_loop', 'calls_closures', 'arrays_maps_strings', 'objects_methods', 'error_catch', 'native_heavy_hook', 'library_example']) {
  check(categories.has(required), `canonical category ${required}`);
}

const gttsResults = [];
for (const workload of canonical.workloads) {
  const r = runBench(workload, 5);
  validateBenchShape(r, workload.name);
  check(r.engine === 'gtts', `${workload.name}: engine gtts`);
  check(r.deterministic === true, `${workload.name}: deterministic`);
  check(JSON.stringify(r.counts) === JSON.stringify(workload.expected_counts), `${workload.name}: expected counts ${JSON.stringify(workload.expected_counts)} vs ${JSON.stringify(r.counts)}`);
  check(r.result.type === workload.expected_result.type && r.result.canonical === workload.expected_result.canonical, `${workload.name}: expected result`);
  const r2 = runBench(workload, 3);
  check(JSON.stringify(r2.counts) === JSON.stringify(r.counts), `${workload.name}: counts stable across runs`);
  gttsResults.push(r);
}

// Cost model and budget behavior.
const modelPath = path.join(REPO_ROOT, 'runtime/bench/cost_model.json');
const model = JSON.parse(fs.readFileSync(modelPath, 'utf8'));
check(model.schema === 'gtts.cost_model.v1', 'cost model schema');
check(model.native_body_included === false, 'cost model native_body_included');
for (const key of ['per_instruction_us', 'per_step_us', 'per_native_call_us', 'per_allocation_us', 'per_frame_base_us']) {
  check(typeof model[key] === 'number' && model[key] >= 0, `cost model ${key}`);
}
check(typeof model.fit_max_abs_error_pct === 'number' && model.fit_max_abs_error_pct >= 0, 'cost model fit_max_abs_error_pct');
check(typeof model.fit_mean_abs_error_pct === 'number' && model.fit_mean_abs_error_pct >= 0, 'cost model fit_mean_abs_error_pct');
check(typeof model.build_profile === 'string' && model.build_profile.length > 0, 'cost model build_profile');
check(typeof model.host_os === 'string' && typeof model.host_arch === 'string', 'cost model host');
for (const workload of canonical.workloads) {
  const key = `fit_error_${workload.name}_pct`;
  check(typeof model[key] === 'number' && Number.isFinite(model[key]), `cost model ${key}`);
}

fs.mkdirSync(TMP_DIR, { recursive: true });
const gttsFile = path.join(TMP_DIR, 'gtts.json');
fs.writeFileSync(gttsFile, JSON.stringify({ schema: 'gtts-bench-results-v1', results: gttsResults }, null, 2));

const reportOver = JSON.parse(runNode(path.join(BENCH_DIR, 'report.mjs'), ['--input', gttsFile, '--budget-us', '10', '--json']));
check(reportOver.schema === 'gtts-bench-report-v1', 'report schema');
check(reportOver.entries.length === canonical.workloads.length, 'report entries');
check(reportOver.entries.some((e) => e.over_budget === true), 'report over-budget classification');
check(reportOver.aggregate.over_budget === true, 'report aggregate over budget');
const reportUnder = JSON.parse(runNode(path.join(BENCH_DIR, 'report.mjs'), ['--input', gttsFile, '--budget-us', '100000', '--json']));
check(reportUnder.aggregate.within_budget === true, 'report aggregate under budget');

// Compare with a synthetic readable result (wall time only, counts null).
const readableResults = gttsResults.map((r, i) => ({
  ...r,
  engine: 'readable',
  counts: null,
  result: null,
  cost: null,
  host: { ...r.host, vm: 'readable', version: 'fixture' },
  timing_us: {
    ...r.timing_us,
    min: r.timing_us.min * 1.1,
    mean: r.timing_us.mean * 1.1,
    p50: r.timing_us.p50 * 1.1,
    p95: r.timing_us.p95 * 1.1,
    p99: r.timing_us.p99 * 1.1,
    samples: r.timing_us.samples.map((x) => x * 1.1),
  },
}));
validateBenchShape(readableResults[0], 'readable fixture');
const readableFile = path.join(TMP_DIR, 'readable.json');
fs.writeFileSync(readableFile, JSON.stringify({ schema: 'gtts-bench-results-v1', results: readableResults }, null, 2));
const compareOut = JSON.parse(runNode(path.join(BENCH_DIR, 'compare.mjs'), ['--gtts', gttsFile, '--readable', readableFile]));
check(compareOut.schema === 'gtts-bench-compare-v1', 'compare schema');
check(compareOut.status === 'compared', 'compare status compared');
check(compareOut.workloads.length === canonical.workloads.length, 'compare workload count');
check(compareOut.aggregate && compareOut.aggregate.matched_workloads === canonical.workloads.length, 'compare aggregate matched');
check(compareOut.aggregate.verdict === 'ok', 'compare verdict ok for faster/within-noise gtts');

const comparePending = JSON.parse(
  runNode(path.join(BENCH_DIR, 'compare.mjs'), ['--gtts', gttsFile], {
    ...process.env,
    GTTS_READABLE_BENCH: path.join(TMP_DIR, 'no-such-readable.json'),
  }),
);
check(comparePending.status === 'awaiting_readable_engine', `compare pending status (got ${comparePending.status})`);
check(comparePending.readable_engine_available === false, 'compare pending readable flag');

if (failures.length > 0) {
  console.error(`bench selftest: FAIL checks=${checks} failures=${failures.length}`);
  for (const f of failures) console.error(`  - ${f}`);
  process.exit(1);
}
console.log(`bench selftest: PASS checks=${checks} workloads=${canonical.workloads.length} categories=${categories.size}`);
