#!/usr/bin/env node
// Fake gt_adhoc_run used only by selftest.mjs to exercise the engine adapters and
// run.mjs end to end without the real VM. Emits a gtts-trace-v1 trace for a fixture;
// when GT_FAKE_MUTANT names a mutant, the readable engine applies it.
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { buildReferenceTrace, MUTANTS } from '../mutants/index.mjs';
import { loadFixture, ensureModuleAdc, sha256File, readHarnessVersion } from '../engines/common.mjs';

const argv = process.argv.slice(2);
let modulePath = null;
let vm = 'gtts';
let fixturePath = null;
let fn = null;
let traceOut = null;
for (let i = 0; i < argv.length; i++) {
  const a = argv[i];
  if (a === '--vm') vm = argv[++i];
  else if (a === '--fixture') fixturePath = argv[++i];
  else if (a === '--fn') fn = argv[++i];
  else if (a === '--trace-json') traceOut = argv[++i];
  else if (a === '--json') {}
  else if (!modulePath) modulePath = a;
}
const { fixture } = loadFixture(fixturePath);
const adc = ensureModuleAdc(fixture, fixturePath);
const trace = buildReferenceTrace(vm, vm);
trace.harnessVersion = readHarnessVersion();
trace.module = { path: fixture.module, sha256: sha256File(adc) };
trace.entry = { frame: fixture.entry.frame ?? null, name: fn || fixture.entry.name };
trace.inputs = { args: fixture.args };
const mutantName = vm === 'readable' ? process.env.GT_FAKE_MUTANT : null;
if (mutantName) {
  const m = MUTANTS.find((x) => x.name === mutantName);
  if (!m) throw new Error('unknown GT_FAKE_MUTANT: ' + mutantName);
  m.build(trace);
}
if (traceOut) {
  mkdirSync(dirname(resolve(traceOut)), { recursive: true });
  writeFileSync(traceOut, JSON.stringify(trace));
}
process.stdout.write(JSON.stringify({ ok: true, adhoc_vm: vm, trace: traceOut }) + '\n');
