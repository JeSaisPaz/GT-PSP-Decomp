#!/usr/bin/env node
// G5 benchmark calibration: runs the canonical workloads through
// gtts_vm_bench, verifies deterministic counts, fits the per-frame cost model
// (least squares with non-negative coefficients) and writes
// runtime/bench/cost_model.json.
//
// Usage: node tools/gtts/bench/calibrate.mjs [--binary PATH] [--iters N]
//          [--warmup N] [--out PATH] [--results PATH] [--json]
import fs from 'node:fs';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const REPO_ROOT = path.resolve(SCRIPT_DIR, '../../..');

function fail(msg) {
  console.error(`calibrate: ${msg}`);
  process.exit(1);
}

function parseArgs(argv) {
  const opts = {
    binary: process.env.GTTS_VM_BENCH || path.join(REPO_ROOT, 'rust/target/release/gtts_vm_bench'),
    iters: 20000,
    warmup: 2000,
    repeats: 7,
    out: path.join(REPO_ROOT, 'runtime/bench/cost_model.json'),
    results: path.join(REPO_ROOT, 'work/gtts-bench/calibration-results.json'),
    json: false,
    no_build: false,
  };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--binary') opts.binary = argv[++i];
    else if (a === '--iters') opts.iters = Number.parseInt(argv[++i], 10);
    else if (a === '--warmup') opts.warmup = Number.parseInt(argv[++i], 10);
    else if (a === '--repeats') opts.repeats = Number.parseInt(argv[++i], 10);
    else if (a === '--out') opts.out = path.resolve(argv[++i]);
    else if (a === '--results') opts.results = path.resolve(argv[++i]);
    else if (a === '--json') opts.json = true;
    else if (a === '--no-build') opts.no_build = true;
    else if (a === '--help' || a === '-h') {
      console.log('usage: calibrate.mjs [--binary PATH] [--iters N] [--warmup N] [--repeats N] [--out PATH] [--results PATH] [--json]');
      process.exit(0);
    } else fail(`unknown argument ${a}`);
  }
  if (!Number.isInteger(opts.iters) || opts.iters < 1) fail('--iters must be >= 1');
  if (!Number.isInteger(opts.warmup) || opts.warmup < 0) fail('--warmup must be >= 0');
  if (!Number.isInteger(opts.repeats) || opts.repeats < 1) fail('--repeats must be >= 1');
  return opts;
}

function ensureBinary(opts) {
  const isDefaultBinary = !process.env.GTTS_VM_BENCH;
  if (!isDefaultBinary || opts.no_build) {
    if (fs.existsSync(opts.binary)) return;
  }
  const cargo = spawnSync(
    'cargo',
    ['build', '--release', '--manifest-path', path.join(REPO_ROOT, 'rust/Cargo.toml'), '-p', 'gtts-vm', '--bin', 'gtts_vm_bench', '--target-dir', path.join(REPO_ROOT, 'rust/target')],
    { cwd: REPO_ROOT, stdio: 'pipe', encoding: 'utf8' },
  );
  if (cargo.status !== 0) {
    fail(`cannot build gtts_vm_bench:\n${cargo.stdout || ''}\n${cargo.stderr || ''}`);
  }
  if (!fs.existsSync(opts.binary)) {
    fail(`gtts_vm_bench not found at ${opts.binary}`);
  }
}

function runWorkload(opts, workload) {
  const fixture = path.join(REPO_ROOT, workload.fixture);
  if (!fs.existsSync(fixture)) fail(`missing fixture ${workload.fixture}`);
  const proc = spawnSync(
    opts.binary,
    [fixture, '--fn', workload.fn, '--iters', String(opts.iters), '--warmup', String(opts.warmup), '--json'],
    { cwd: REPO_ROOT, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 },
  );
  if (proc.status !== 0) {
    fail(`benchmark failed for ${workload.name} (exit ${proc.status}):\n${proc.stderr || proc.stdout}`);
  }
  let result;
  try {
    result = JSON.parse(proc.stdout);
  } catch (err) {
    fail(`benchmark for ${workload.name} did not emit JSON: ${err.message}`);
  }
  if (result.schema !== 'gtts-bench-v1') fail(`${workload.name}: bad schema ${result.schema}`);
  if (result.engine !== 'gtts') fail(`${workload.name}: expected engine gtts, got ${result.engine}`);
  if (result.deterministic !== true) fail(`${workload.name}: counts are not deterministic`);
  for (const key of ['instructions', 'steps', 'native_calls', 'allocations']) {
    if (!result.counts || result.counts[key] !== workload.expected_counts[key]) {
      fail(
        `${workload.name}: expected ${key}=${workload.expected_counts[key]}, got ${result.counts ? result.counts[key] : 'null'}`,
      );
    }
  }
  if (workload.expected_result) {
    if (result.result.type !== workload.expected_result.type || result.result.canonical !== workload.expected_result.canonical) {
      fail(`${workload.name}: unexpected result ${JSON.stringify(result.result)}`);
    }
  }
  return result;
}

// Solve dense linear system A x = b with partial-pivot Gaussian elimination.
function solveLinear(A, b) {
  const n = b.length;
  const M = A.map((row, i) => [...row, b[i]]);
  for (let col = 0; col < n; col++) {
    let pivot = col;
    for (let r = col + 1; r < n; r++) {
      if (Math.abs(M[r][col]) > Math.abs(M[pivot][col])) pivot = r;
    }
    if (Math.abs(M[pivot][col]) < 1e-15) return null;
    if (pivot !== col) {
      const tmp = M[col];
      M[col] = M[pivot];
      M[pivot] = tmp;
    }
    const div = M[col][col];
    for (let c = col; c <= n; c++) M[col][c] /= div;
    for (let r = 0; r < n; r++) {
      if (r === col) continue;
      const factor = M[r][col];
      if (factor === 0) continue;
      for (let c = col; c <= n; c++) M[r][c] -= factor * M[col][c];
    }
  }
  return M.map((row) => row[n]);
}

// Least-squares fit features -> y with non-negative coefficients (active-set:
// drop the most negative non-intercept feature and refit).
function fitNonNegative(rows, y) {
  const d = rows[0].length;
  let active = Array.from({ length: d }, (_, i) => i);
  for (;;) {
    const k = active.length;
    const AtA = Array.from({ length: k }, () => new Array(k).fill(0));
    const Aty = new Array(k).fill(0);
    for (let r = 0; r < rows.length; r++) {
      for (let i = 0; i < k; i++) {
        const xi = rows[r][active[i]];
        Aty[i] += xi * y[r];
        for (let j = 0; j < k; j++) AtA[i][j] += xi * rows[r][active[j]];
      }
    }
    // Tiny ridge for numerical stability without materially changing the fit.
    const scale = Math.max(1, ...AtA.flat().map(Math.abs));
    for (let i = 0; i < k; i++) AtA[i][i] += 1e-9 * scale;
    const solved = solveLinear(AtA, Aty);
    if (!solved) fail('calibration fit is singular');
    let worst = -1;
    let worstVal = -1e-12;
    for (let i = 0; i < k; i++) {
      if (solved[i] < worstVal) {
        worstVal = solved[i];
        worst = i;
      }
    }
    if (worst === -1) {
      const full = new Array(d).fill(0);
      for (let i = 0; i < k; i++) full[active[i]] = Math.max(0, solved[i]);
      return full;
    }
    active = active.filter((_, i) => i !== worst);
    if (active.length === 0) fail('calibration fit produced no non-negative solution');
  }
}

function round(x, digits = 12) {
  if (!Number.isFinite(x)) return 0;
  const p = 10 ** digits;
  return Math.round(x * p) / p;
}

function main() {
  const opts = parseArgs(process.argv.slice(2));
  ensureBinary(opts);
  const canonicalPath = path.join(SCRIPT_DIR, 'canonical.json');
  const canonical = JSON.parse(fs.readFileSync(canonicalPath, 'utf8'));
  if (!Array.isArray(canonical.workloads) || canonical.workloads.length < 4) {
    fail('canonical.json must list at least 4 workloads');
  }
  const results = [];
  for (const workload of canonical.workloads) {
    // Minimum p50 over repeated benchmark processes: contention only slows a
    // run, and every repeat still verifies deterministic counts/result.
    const runs = [];
    for (let r = 0; r < opts.repeats; r++) runs.push(runWorkload(opts, workload));
    runs.sort((a, b) => a.timing_us.p50 - b.timing_us.p50);
    const best = runs[0];
    results.push({ name: workload.name, workload, result: best, p50_runs: runs.map((r) => r.timing_us.p50) });
  }

  // Features: [1, instructions, native_calls, allocations, calls]. The call
  // count (total VM call_value invocations, including script/method/class/native
  // calls) is the missing per-call frame-setup cost term; without it the
  // release model could not fit the tiny callback/error workloads within 15%.
  // steps is constant across standalone workloads (one run_loop per call), so
  // per_step_us is fixed at 0 and absorbed into per_frame_base_us; the estimator
  // still supports future per-step/binary/attr/string coefficients.
  const rows = results.map(({ result }) => [
    1,
    result.counts.instructions,
    result.counts.native_calls,
    result.counts.allocations,
    result.diagnostics?.calls ?? 0,
    result.diagnostics?.binary_ops ?? 0,
    result.diagnostics?.attr_ops ?? 0,
    result.diagnostics?.string_bytes ?? 0,
  ]);
  const y = results.map(({ result }) => result.timing_us.p50);
  // Relative-error weighted fit with a positive instruction coefficient floor
  // (288 instructions must exceed a 10us budget) and IRLS minimax relative error
  // over the remaining features. Small workloads otherwise carry negligible
  // absolute weight and are ignored by an unweighted least-squares fit.
  const MIN_INSTRUCTION_US = 0.04;
  const featureIndexes = [0, 2, 3, 4, 5, 6, 7]; // base, native, alloc, calls, binary, attr, string
  const residualRows = rows.map((row) => featureIndexes.map((idx) => row[idx]));
  const residualY = y.map((v, i) => v - rows[i][1] * MIN_INSTRUCTION_US);
  let weights = y.map((v) => (Number.isFinite(v) && v > 0 ? 1 / v : 1));
  let bestBeta = null;
  let bestMaxError = Infinity;
  for (let iter = 0; iter < 80; iter++) {
    const weightedRows = residualRows.map((row, i) => row.map((x) => x * weights[i]));
    const weightedY = residualY.map((v, i) => v * weights[i]);
    const other = fitNonNegative(weightedRows, weightedY);
    const estimates = results.map(({ result }, i) =>
      MIN_INSTRUCTION_US * rows[i][1] + residualRows[i].reduce((sum, x, j) => sum + x * other[j], 0));
    const relativeErrors = estimates.map((est, i) => (est - y[i]) / y[i]);
    const maxError = Math.max(...relativeErrors.map(Math.abs));
    if (maxError < bestMaxError) {
      bestMaxError = maxError;
      bestBeta = [other[0], MIN_INSTRUCTION_US, other[1], other[2], other[3], other[4], other[5], other[6]];
    }
    weights = y.map((v, i) => 1 / (v * Math.max(Math.abs(relativeErrors[i]), 0.002)));
  }
  if (!bestBeta) fail('calibration fit produced no solution');
  const beta = bestBeta;
  const [base, perInstr, perNative, perAlloc, perCall, perBinary, perAttr, perString] = beta;

  const firstHost = results[0].result.host;
  const hostLabel = `${firstHost.os}/${firstHost.arch}/${firstHost.hostname} (${firstHost.build_profile}, ${firstHost.vm} ${firstHost.version})`;
  const model = {
    schema: 'gtts.cost_model.v1',
    model_version: `gtts-cost-${firstHost.build_profile}-v1`,
    reference_host: hostLabel,
    generated_by: 'tools/gtts/bench/calibrate.mjs',
    native_body_included: false,
    per_instruction_us: round(perInstr),
    per_step_us: 0.0,
    per_native_call_us: round(perNative),
    per_allocation_us: round(perAlloc),
    per_call_us: round(perCall),
    per_binary_op_us: round(perBinary),
    per_attr_op_us: round(perAttr),
    per_string_byte_us: round(perString),
    per_frame_base_us: round(Math.max(0, base)),
    calibration_note:
      'release-profile non-negative IRLS minimax-relative-error fit on least-contended (minimum-of-repeats) p50 wall time over canonical workloads; per_instruction_us fixed at positive floor 0.04us; features include instructions, native calls, allocations, calls, binary ops, attr ops and string bytes; steps constant per standalone call absorbed in base; native body time excluded',
  };

  // Fit quality (estimated vs measured p50). Kept flat in the model JSON so
  // the flat cost-model parser and gtmod check can cite calibration quality.
  const errors = results.map(({ name, workload, result }, i) => {
    const estimate =
      model.per_frame_base_us +
      model.per_instruction_us * result.counts.instructions +
      model.per_step_us * result.counts.steps +
      model.per_native_call_us * result.counts.native_calls +
      model.per_allocation_us * result.counts.allocations +
      model.per_call_us * (result.diagnostics?.calls ?? 0) +
      model.per_binary_op_us * (result.diagnostics?.binary_ops ?? 0) +
      model.per_attr_op_us * (result.diagnostics?.attr_ops ?? 0) +
      model.per_string_byte_us * (result.diagnostics?.string_bytes ?? 0);
    return {
      name,
      category: workload.category,
      reference_stat: 'p50',
      reference_us: result.timing_us.p50,
      mean_us: result.timing_us.mean,
      estimate_us: estimate,
      error_pct: ((estimate - result.timing_us.p50) / result.timing_us.p50) * 100,
    };
  });
  const absErrors = errors.map((e) => Math.abs(e.error_pct));
  model.build_profile = firstHost.build_profile;
  model.host_os = firstHost.os;
  model.host_arch = firstHost.arch;
  model.host_name = firstHost.hostname;
  model.fit_workloads = errors.length;
  model.fit_reference_stat = 'p50';
  model.fit_max_abs_error_pct = round(Math.max(...absErrors));
  model.fit_mean_abs_error_pct = round(absErrors.reduce((a, b) => a + b, 0) / absErrors.length);
  for (const e of errors) {
    model[`fit_error_${e.name}_pct`] = round(e.error_pct);
  }
  fs.mkdirSync(path.dirname(opts.out), { recursive: true });
  fs.writeFileSync(opts.out, `${JSON.stringify(model, null, 2)}\n`);
  fs.mkdirSync(path.dirname(opts.results), { recursive: true });
  fs.writeFileSync(
    opts.results,
    `${JSON.stringify({ schema: 'gtts-bench-calibration-v1', model, generated_at: new Date().toISOString(), results: results.map((r) => r.result) }, null, 2)}\n`,
  );

  const summary = {
    schema: 'gtts-bench-calibration-summary-v1',
    workloads: results.length,
    model_file: path.relative(REPO_ROOT, opts.out),
    results_file: path.relative(REPO_ROOT, opts.results),
    model,
    fit: errors,
    max_abs_error_pct: Math.max(...errors.map((e) => Math.abs(e.error_pct))),
  };
  if (opts.json) {
    console.log(JSON.stringify(summary, null, 2));
  } else {
    console.log(
      `calibrate: workloads=${results.length} model=${path.relative(REPO_ROOT, opts.out)} base=${model.per_frame_base_us}us instr=${model.per_instruction_us}us native=${model.per_native_call_us}us alloc=${model.per_allocation_us}us call=${model.per_call_us}us max_fit_error=${summary.max_abs_error_pct.toFixed(1)}%`,
    );
  }
}

main();
