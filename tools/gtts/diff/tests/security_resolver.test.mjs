#!/usr/bin/env node
// V11 C1 regression: a mod without permissions=["fs"] must not reach
// gtts:unsafe/fs natives through gt_adhoc_run --vm gtts by bare name, raw FFI
// registration, or IMPORT.
import { spawnSync } from 'node:child_process';
import { mkdtempSync, writeFileSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const repoRoot = resolve(here, '..', '..', '..', '..');
const runner = join(repoRoot, 'build', 'runtime', 'gt_adhoc_run');
const cli = join(repoRoot, 'tools', 'gtts', 'gtts.mjs');
const dir = mkdtempSync(join(tmpdir(), 'gtts-sec-'));

function buildTs(source, name, extra = []) {
  const src = join(dir, `${name}.ts`);
  const out = join(dir, `${name}.adc`);
  writeFileSync(src, source);
  const r = spawnSync(process.execPath, [cli, 'build', src, '-o', out, '--json', ...extra], {
    cwd: repoRoot,
    encoding: 'utf8',
  });
  if (r.status !== 0) throw new Error(`compile ${name}: ${r.stderr || r.stdout}`);
  return out;
}

function runFixture(name, adc, fixtureExtra = {}) {
  const fixture = {
    fixtureFormat: 'gtts-fixture-v1',
    name,
    kind: 'security',
    module: adc,
    entry: { frame: null, name: 'run' },
    args: [],
    natives: [],
    ...fixtureExtra,
  };
  const fpath = join(dir, `${name}.json`);
  writeFileSync(fpath, JSON.stringify(fixture));
  const r = spawnSync(runner, [adc, '--vm', 'gtts', '--fixture', fpath, '--fn', 'run', '--json'], {
    cwd: repoRoot,
    encoding: 'utf8',
  });
  if (r.status !== 0 && !r.stdout.trim()) {
    throw new Error(`${name}: runner exit ${r.status}: ${r.stderr}`);
  }
  return JSON.parse(r.stdout.trim().split('\n').pop());
}

function denied(name, out) {
  const calls = Array.isArray(out.nativeCalls) ? out.nativeCalls.length : 0;
  if (out.ok === true || calls !== 0) {
    throw new Error(`${name}: unsafe fs native was reachable: ${JSON.stringify(out)}`);
  }
  console.log(`${name}: denied (ok=false error=${out.error?.code || 'none'} nativeCalls=${calls})`);
}

try {
  const bare = buildTs(
    'export function run(): int {\n  const f = __varSyms(["gtts_unsafe_fs_readText", "gtts_unsafe_fs_readText"], 0);\n  f("x");\n  return 1;\n}\n',
    'bare',
    ['--mode', 'exact']);
  denied('bare', runFixture('sec_bare', bare));

  const raw = runFixture('sec_raw_ffi', bare, {
    natives: [{ id: '0x3838e8', fn: 'gtts_unsafe_fs_readText', arity: 1, contract: 'raw FFI' }],
  });
  denied('raw_ffi', raw);

  const imp = buildTs(
    'import { readText } from "gtts:unsafe/fs";\nexport function run(): int {\n  const r = readText("x");\n  return 1;\n}\n',
    'import',
    ['--mode', 'mod', '--permissions', 'fs']);
  const imported = runFixture('sec_import', imp, {
    profile: {
      id: 'no-fs-permission',
      permissions: [],
      unsafe: true,
      playerGranted: true,
      imports: [{ module: 'gtts:unsafe/fs', name: 'readText' }],
    },
  });
  denied('import', imported);

  const allowed = runFixture('sec_allowed', imp, {
    profile: {
      id: 'fs-granted',
      permissions: ['fs'],
      unsafe: true,
      playerGranted: true,
      imports: [{ module: 'gtts:unsafe/fs', name: 'readText' }],
    },
  });
  const allowedCalls = Array.isArray(allowed.nativeCalls) ? allowed.nativeCalls.length : 0;
  if (allowed.ok !== true || allowedCalls < 1) {
    throw new Error(`allowed: granted+imported fs native was not invocable: ${JSON.stringify(allowed)}`);
  }
  console.log(`allowed: invoked (nativeCalls=${allowedCalls})`);
  console.log('security_resolver PASS (bare, raw FFI, import denied; allowed path invoked)');
} finally {
  rmSync(dir, { recursive: true, force: true });
}
