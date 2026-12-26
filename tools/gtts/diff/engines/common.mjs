// Shared engine adapter for direct function-level fixtures.
// Invokes the standalone runner (gt_adhoc_run, or GT_ADHOC_RUN / GT_<ENGINE>_RUNNER)
// with `--vm <engine> --fixture <fixture.json> --trace-json <out> --json`.
// Runners that only emit a result JSON are adapted into a minimal gtts-trace-v1
// completion event (result + native call sequence + error) so comparison can start
// as soon as an engine executes; full boundary traces are used when present.
import { spawnSync } from 'node:child_process';
import { existsSync, readFileSync, writeFileSync, mkdirSync, statSync, readdirSync, rmSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { dirname, resolve, isAbsolute, join, basename } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..', '..');
export const FIXTURE_FORMAT = 'gtts-fixture-v1';
export const TRACE_FORMAT = 'gtts-trace-v1';

export function readHarnessVersion() {
  const file = join(repoRoot, 'work', 'gtts-diff', 'HARNESS_VERSION');
  if (!existsSync(file)) throw new Error('missing work/gtts-diff/HARNESS_VERSION');
  const v = readFileSync(file, 'utf8').trim();
  if (!v) throw new Error('empty HARNESS_VERSION');
  return v;
}

export function sha256File(file) {
  return createHash('sha256').update(readFileSync(file)).digest('hex');
}

export function loadFixture(fixturePath) {
  const file = resolve(fixturePath);
  const fixture = JSON.parse(readFileSync(file, 'utf8'));
  if (fixture.fixtureFormat !== FIXTURE_FORMAT) {
    throw new Error(`${fixturePath}: fixtureFormat must be ${FIXTURE_FORMAT}`);
  }
  if (typeof fixture.name !== 'string' || typeof fixture.module !== 'string' || typeof fixture.entry?.name !== 'string') {
    throw new Error(`${fixturePath}: fixture needs name, module and entry.name`);
  }
  if (!Array.isArray(fixture.args)) throw new Error(`${fixturePath}: fixture.args must be an array`);
  return { file, fixture, dir: dirname(file) };
}

export function resolveModulePath(fixture) {
  return isAbsolute(fixture.module) ? fixture.module : resolve(repoRoot, fixture.module);
}

// Compile a TypeScript fixture module through gtts build (mod mode by default) into work/gtts-diff/adc/.
export function ensureModuleAdc(fixture, fixtureFile) {
  const modPath = resolveModulePath(fixture);
  if (!modPath.endsWith('.ts')) {
    if (!existsSync(modPath)) throw new Error(`fixture module not found: ${modPath}`);
    return modPath;
  }
  const outDir = join(repoRoot, 'work', 'gtts-diff', 'adc');
  mkdirSync(outDir, { recursive: true });
  const mode = fixture.compile?.mode || 'mod';
  const out = join(outDir, `${basename(modPath).replace(/\.ts$/, '')}.${mode}.adc`);
  if (existsSync(out) && statSync(out).mtimeMs >= statSync(modPath).mtimeMs) return out;
  const cli = join(repoRoot, 'tools', 'gtts', 'gtts.mjs');
  const r = spawnSync(process.execPath, [cli, 'build', modPath, '-o', out, '--mode', mode, '--json'], {
    cwd: repoRoot,
    encoding: 'utf8',
    timeout: 120000,
  });
  if (r.status !== 0) {
    throw new Error(`compiling ${fixture.module} failed: ${(r.stderr || r.stdout || '').trim()}`);
  }
  return out;
}

export function findRunner(engine, explicitRunner) {
  const envKey = engine === 'readable' ? 'GT_READABLE_RUNNER' : engine === 'gtts' ? 'GT_GTTS_RUNNER' : 'GT_RECOMPILED_RUNNER';
  const candidates = engine === 'recompiled'
    ? [
        explicitRunner,
        process.env[envKey],
        join(repoRoot, 'build', 'runtime', 'gt_adhoc_recomp_run'),
        join(repoRoot, 'work', 'recomp', 'build', 'gt_adhoc_recomp_run'),
        join(repoRoot, 'work', 'recomp', 'build', 'gt_headless'),
        join(repoRoot, 'build', 'runtime', 'gt_headless'),
      ].filter(Boolean)
    : [
        explicitRunner,
        process.env[envKey],
        process.env.GT_ADHOC_RUN,
        join(repoRoot, 'build', 'runtime', 'gt_adhoc_run'),
        join(repoRoot, 'build', 'gt_adhoc_run'),
      ].filter(Boolean);
  for (const c of candidates) {
    const p = isAbsolute(c) ? c : resolve(repoRoot, c);
    if (existsSync(p)) {
      try {
        statSync(p);
      } catch {
        continue;
      }
      return p;
    }
  }
  return null;
}

export function canonicalTraceSkeleton({ fixture, fixtureFile, modulePath, engine, harnessVersion }) {
  return {
    traceFormat: TRACE_FORMAT,
    harnessVersion,
    engine,
    adhoc_vm: engine,
    module: {
      path: fixture.module,
      sha256: sha256File(modulePath),
    },
    entry: { frame: fixture.entry.frame ?? null, name: fixture.entry.name },
    inputs: {
      args: fixture.args,
      ...(fixture.nativeFixture ? { nativeFixture: fixture.nativeFixture } : {}),
    },
    events: [],
    result: { ok: true, value: null, error: null },
  };
}

// Accept a full trace or adapt a plain runner JSON result into a minimal trace.
export function adaptRunnerOutput(raw, { fixture, fixtureFile, modulePath, engine, harnessVersion }) {
  const canonicalize = (trace) => {
    const out = { ...trace };
    out.harnessVersion = harnessVersion;
    if (fixture.module) out.module = { ...(trace.module || {}), path: fixture.module };
    out.entry = {
      ...(trace.entry || {}),
      frame: fixture.entry.frame ?? trace.entry?.frame ?? null,
      name: fixture.entry.name,
    };
    if (Array.isArray(fixture.args)) out.inputs = { ...(trace.inputs || {}), args: fixture.args };
    return out;
  };
  if (raw && raw.traceFormat === TRACE_FORMAT) return canonicalize(raw);
  if (raw && raw.trace && raw.trace.traceFormat === TRACE_FORMAT) return canonicalize(raw.trace);
  const trace = canonicalTraceSkeleton({ fixture, fixtureFile, modulePath, engine, harnessVersion });
  const error = raw?.error ?? raw?.exception ?? null;
  const nativeCalls = raw?.nativeCalls ?? raw?.natives ?? [];
  trace.events.push({
    seq: 0,
    kind: 'boundary',
    boundary: 'completion',
    thread: {
      id: 1,
      state: error ? 'error' : 'done',
      exception: null,
    },
    frames: [],
    roots: { globals: { t: 'nil' }, stacks: [] },
    objects: {},
    nativeCalls,
    error,
  });
  trace.result = {
    ok: raw?.ok ?? !error,
    value: raw?.result ?? raw?.value ?? null,
    error: raw?.resultError ?? error ?? null,
  };
  return trace;
}

export function runFixtureFixture(engine, fixtureArg, opts = {}) {
  const { file: fixtureFile, fixture } = loadFixture(fixtureArg);
  const harnessVersion = readHarnessVersion();
  const modulePath = opts.modulePath || ensureModuleAdc(fixture, fixtureFile);
  const runner = findRunner(engine, opts.runner);
  if (!runner) {
    return {
      engine,
      fixture: fixture.name,
      available: false,
      reason: 'runner_not_found',
      runner: null,
      trace: null,
    };
  }
  const traceOut = opts.traceOut || join(repoRoot, 'work', 'gtts-diff', 'traces', `${fixture.name}.${engine}.trace.json`);
  mkdirSync(dirname(traceOut), { recursive: true });
  try { rmSync(traceOut, { force: true }); } catch {}
  const args = engine === 'recompiled'
    ? [
        '--adhoc-oracle-fixture', fixtureFile,
        '--trace-json', traceOut,
        '--adhoc-oracle-module', modulePath,
        '--adhoc-oracle-entry', fixture.entry.name,
        '--adhoc-oracle-patch', '0101',
        '--no-pace',
        '--log', join(repoRoot, 'work', 'gtts-diff', 'oracle-headless.log'),
        ...(Array.isArray(opts.extraArgs) ? opts.extraArgs : []),
      ]
    : [
        modulePath,
        '--vm',
        engine,
        '--fixture',
        fixtureFile,
        '--fn',
        fixture.entry.name,
        '--trace-json',
        traceOut,
        '--json',
        ...(Array.isArray(opts.extraArgs) ? opts.extraArgs : []),
      ];
  const r = spawnSync(runner, args, {
    cwd: repoRoot,
    encoding: 'utf8',
    timeout: opts.timeoutMs ?? 60000,
  });
  if (r.error) {
    const error = String(r.error);
    return { engine, fixture: fixture.name, available: true, ok: false, error, reason: error, trace: null };
  }
  let raw = null;
  if (existsSync(traceOut)) {
    try {
      raw = JSON.parse(readFileSync(traceOut, 'utf8'));
    } catch (err) {
      const error = `bad trace json: ${err.message}`;
      return { engine, fixture: fixture.name, available: true, ok: false, error, reason: error, trace: null };
    }
  }
  if (!raw) {
    const text = (r.stdout || '').trim();
    try {
      raw = JSON.parse(text);
    } catch {
      const error = `runner emitted no trace (exit ${r.status}${r.signal ? `, signal ${r.signal}` : ''}): ${(r.stderr || text).slice(0, 400)}`;
      return {
        engine,
        fixture: fixture.name,
        available: true,
        ok: false,
        error,
        reason: error,
        trace: null,
      };
    }
  }
  if (r.status !== 0 && r.status !== 1) {
    const error = `runner exit ${r.status}: ${(r.stderr || '').slice(0, 400)}`;
    return { engine, fixture: fixture.name, available: true, ok: false, error, reason: error, trace: null };
  }
  const trace = adaptRunnerOutput(raw, { fixture, fixtureFile, modulePath, engine, harnessVersion });
  try {
    writeFileSync(traceOut, JSON.stringify(trace, null, 2) + '\n');
  } catch {
    // traceOut is a convenience cache; comparison uses the returned trace.
  }
  return { engine, fixture: fixture.name, available: true, ok: true, exitStatus: r.status, trace, tracePath: traceOut };
}

export function listFixtures(dir = join(repoRoot, 'tests', 'gtts', 'diff', 'fixtures')) {
  const out = [];
  if (!existsSync(dir)) return out;
  const walk = (d) => {
    for (const name of readdirSync(d).sort()) {
      const p = join(d, name);
      const st = statSync(p);
      if (st.isDirectory()) walk(p);
      else if (name.endsWith('.json') && !name.startsWith('_')) out.push(p);
    }
  };
  walk(dir);
  return out.sort();
}
