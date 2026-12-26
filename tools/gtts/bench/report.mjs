#!/usr/bin/env node
// G5 benchmark report: aggregates gtts-bench-v1 results, estimates per-frame
// cost from runtime/bench/cost_model.json and reports per-workload/aggregate
// budget comparisons.
//
// Usage: node tools/gtts/bench/report.mjs [--input FILE]... [--json]
//          [--budget-us U] [--cost-model PATH] [--iters N] [--out PATH]
import fs from 'node:fs';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const REPO_ROOT = path.resolve(SCRIPT_DIR, '../../..');

function fail(msg) {
  console.error(`report: ${msg}`);
  process.exit(1);
}

function parseArgs(argv) {
  const opts = {
    inputs: [],
    json: false,
    budget_us: null,
    cost_model: path.join(REPO_ROOT, 'runtime/bench/cost_model.json'),
    binary: process.env.GTTS_VM_BENCH || path.join(REPO_ROOT, 'rust/target/debug/gtts_vm_bench'),
    iters: null,
    out: null,
  };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--input' || a === '-i') opts.inputs.push(path.resolve(argv[++i]));
    else if (a === '--json') opts.json = true;
    else if (a === '--budget-us') opts.budget_us = Number.parseFloat(argv[++i]);
    else if (a === '--cost-model') opts.cost_model = path.resolve(argv[++i]);
    else if (a === '--binary') opts.binary = argv[++i];
    else if (a === '--iters') opts.iters = Number.parseInt(argv[++i], 10);
    else if (a === '--out') opts.out = path.resolve(argv[++i]);
    else if (a === '--help' || a === '-h') {
      console.log('usage: report.mjs [--input FILE]... [--json] [--budget-us U] [--cost-model PATH] [--iters N] [--out PATH]');
      process.exit(0);
    } else if (!a.startsWith('--')) opts.inputs.push(path.resolve(a));
    else fail(`unknown argument ${a}`);
  }
  if (opts.budget_us !== null && (!Number.isFinite(opts.budget_us) || opts.budget_us < 0)) {
    fail('--budget-us must be a non-negative number');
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

function runCanonical(opts) {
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
    if (proc.status !== 0) fail(`benchmark failed for ${workload.name}: ${proc.stderr || proc.stdout}`);
    results.push(JSON.parse(proc.stdout));
  }
  return results;
}

function loadCostModel(opts) {
  if (!fs.existsSync(opts.cost_model)) fail(`cost model not found at ${opts.cost_model}`);
  const model = JSON.parse(fs.readFileSync(opts.cost_model, 'utf8'));
  for (const key of ['per_instruction_us', 'per_step_us', 'per_native_call_us', 'per_allocation_us', 'per_frame_base_us']) {
    if (typeof model[key] !== 'number' || !Number.isFinite(model[key]) || model[key] < 0) {
      fail(`cost model field ${key} must be a finite non-negative number`);
    }
  }
  if (model.native_body_included !== false) fail('cost model must set native_body_included=false');
  return model;
}

function estimateUs(model, counts, diagnostics) {
  if (!counts) return null;
  const us =
    model.per_frame_base_us +
    model.per_instruction_us * counts.instructions +
    model.per_step_us * counts.steps +
    model.per_native_call_us * counts.native_calls +
    model.per_allocation_us * counts.allocations +
    (model.per_call_us || 0) * (diagnostics?.calls || 0) +
    (model.per_binary_op_us || 0) * (diagnostics?.binary_ops || 0) +
    (model.per_attr_op_us || 0) * (diagnostics?.attr_ops || 0) +
    (model.per_string_byte_us || 0) * (diagnostics?.string_bytes || 0);
  return Math.max(0, us);
}

function workloadName(result) {
  const base = path.basename(result.module?.path || result.function || 'unknown', '.adc');
  return base;
}

function round(x, digits = 6) {
  if (x === null || !Number.isFinite(x)) return null;
  const p = 10 ** digits;
  return Math.round(x * p) / p;
}

function main() {
  const opts = parseArgs(process.argv.slice(2));
  const model = loadCostModel(opts);
  let results;
  if (opts.inputs.length > 0) {
    results = [];
    for (const input of opts.inputs) {
      if (!fs.existsSync(input)) fail(`input not found: ${input}`);
      flattenResults(JSON.parse(fs.readFileSync(input, 'utf8')), results);
    }
  } else {
    results = runCanonical(opts);
  }
  if (results.length === 0) fail('no benchmark results found');

  const entries = results.map((result) => {
    if (result.schema !== 'gtts-bench-v1') fail(`unexpected schema ${result.schema}`);
    const counts = result.counts || null;
    const diagnostics = result.diagnostics || null;
    const estimated = result.engine === 'gtts' ? estimateUs(model, counts, diagnostics) : null;
    const budget = opts.budget_us;
    return {
      name: workloadName(result),
      engine: result.engine,
      function: result.function,
      module_hash: result.module?.hash || null,
      counts,
      diagnostics,
      timing_us: {
        min: round(result.timing_us.min),
        mean: round(result.timing_us.mean),
        p50: round(result.timing_us.p50),
        p95: round(result.timing_us.p95),
        p99: round(result.timing_us.p99),
      },
      estimated_us: round(estimated),
      budget_us: budget,
      over_budget: estimated !== null && budget !== null ? estimated > budget : null,
      within_budget: estimated !== null && budget !== null ? estimated <= budget : null,
      native_body_included: false,
      note: 'estimated VM script CPU time; native body time excluded',
    };
  });

  const gttsEntries = entries.filter((e) => e.engine === 'gtts');
  const totalEstimated = gttsEntries.reduce((sum, e) => sum + (e.estimated_us || 0), 0);
  const totalP50 = entries.reduce((sum, e) => sum + (e.timing_us.p50 || 0), 0);
  const aggregate = {
    workloads: entries.length,
    gtts_workloads: gttsEntries.length,
    total_estimated_us: round(totalEstimated),
    budget_us: opts.budget_us,
    over_budget: opts.budget_us !== null ? totalEstimated > opts.budget_us : null,
    within_budget: opts.budget_us !== null ? totalEstimated <= opts.budget_us : null,
    total_p50_us: round(totalP50),
    native_body_included: false,
    note: 'aggregate per-frame estimate for running every reported workload/handler once per frame; native body time excluded',
  };
  const report = {
    schema: 'gtts-bench-report-v1',
    cost_model: {
      path: path.relative(REPO_ROOT, opts.cost_model),
      model_version: model.model_version,
      reference_host: model.reference_host,
      native_body_included: false,
    },
    budget_us: opts.budget_us,
    entries,
    aggregate,
  };
  const text = opts.json ? `${JSON.stringify(report, null, 2)}\n` : renderText(report);
  if (opts.out) fs.writeFileSync(opts.out, text);
  process.stdout.write(text);
}

function renderText(report) {
  const lines = [];
  lines.push(`GTTS benchmark report (${report.cost_model.model_version}, budget_us=${report.budget_us ?? 'unset'})`);
  lines.push('workload                 engine  instr  steps  native  alloc  p50_us    p95_us    p99_us    est_us    over');
  for (const e of report.entries) {
    const c = e.counts || {};
    lines.push(
      [
        e.name.padEnd(24),
        e.engine.padEnd(7),
        String(c.instructions ?? '-').padStart(5),
        String(c.steps ?? '-').padStart(6),
        String(c.native_calls ?? '-').padStart(7),
        String(c.allocations ?? '-').padStart(5),
        String(e.timing_us.p50 ?? '-').padStart(9),
        String(e.timing_us.p95 ?? '-').padStart(9),
        String(e.timing_us.p99 ?? '-').padStart(9),
        String(e.estimated_us ?? '-').padStart(9),
        String(e.over_budget ?? '-').padStart(5),
      ].join('  '),
    );
  }
  lines.push(
    `aggregate: workloads=${report.aggregate.workloads} total_est_us=${report.aggregate.total_estimated_us} budget_us=${report.aggregate.budget_us ?? 'unset'} over_budget=${report.aggregate.over_budget ?? 'unset'}`,
  );
  return `${lines.join('\n')}\n`;
}

main();
