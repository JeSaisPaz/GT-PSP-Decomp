#!/usr/bin/env node
// G6 optimiser tests: per-pass switch fixtures, deterministic output, codec
// validation, gtts-vm deterministic instruction counts, and unoptimised vs
// optimised semantic equivalence on the standalone engines.
import { spawnSync } from 'node:child_process';
import { existsSync, mkdtempSync, readFileSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseModule } from '../../../adhoc/lib/adc.mjs';
import { walkFrames } from '../../../adhoc/lib/ir.mjs';
import { optimize, PASS_NAMES, jumpThreading } from '../opt/index.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const root = resolve(here, '..', '..', '..', '..');
const cli = resolve(root, 'tools', 'gtts', 'gtts.mjs');
const dump = resolve(root, 'tools', 'adhoc', 'adc_dump.py');
const runner = process.env.GT_ADHOC_RUN || resolve(root, 'build', 'runtime', 'gt_adhoc_run');
// The engine comparisons need the runner: one line instead of a failure for each fixture.
if (!existsSync(runner)) {
  console.error(`opt tests: ${runner} is not built. Build it (cmake --build <runtime build> --target gt_adhoc_run) or set GT_ADHOC_RUN.`);
  process.exit(1);
}
const outDir = mkdtempSync(join(tmpdir(), 'gtts-opt-'));
const spec = JSON.parse(readFileSync(join(here, 'opt', 'fixtures.json'), 'utf8'));

let checks = 0;
let failures = 0;
function check(cond, message) {
  checks++;
  if (!cond) {
    failures++;
    console.error('FAIL: ' + message);
  }
}

function runNode(args, opts = {}) {
  return spawnSync(process.execPath, args, { cwd: root, encoding: 'utf8', ...opts });
}

function compile(tsPath, outPath, opt, mode = 'mod') {
  const r = runNode([cli, 'build', tsPath, '-o', outPath, '--mode', mode, '--opt', opt, '--json']);
  if (r.status !== 0) {
    throw new Error(`compile ${tsPath} --opt ${opt} failed: ${r.stdout} ${r.stderr}`);
  }
  return readFileSync(outPath);
}

function instructionCount(bytes) {
  const ir = parseModule(bytes);
  let count = 0;
  let frames = 0;
  walkFrames(ir.root, (frame) => {
    frames++;
    count += frame.instructions.length;
  });
  return { count, frames };
}

function checkTargets(bytes, label) {
  const ir = parseModule(bytes);
  let bad = null;
  walkFrames(ir.root, (frame) => {
    for (const ins of frame.instructions) {
      if (ins.operands && ins.operands.target !== undefined) {
        const t = ins.operands.target;
        if (!Number.isInteger(t) || t < 0 || t > frame.instructions.length) {
          bad = `${label}: target ${t} out of range in frame (${frame.instructions.length})`;
        }
      }
      if (ins.line !== undefined && (!Number.isInteger(ins.line) || ins.line < 0)) {
        bad = `${label}: invalid line ${ins.line}`;
      }
    }
  });
  check(!bad, bad || '');
}

function benchBinary() {
  const candidates = [
    process.env.GTTS_VM_BENCH,
    join(root, 'rust', 'target', 'debug', 'gtts_vm_bench'),
    join(root, 'rust', 'target', 'release', 'gtts_vm_bench'),
  ].filter(Boolean);
  for (const c of candidates) if (existsSync(c)) return c;
  const r = spawnSync('cargo', ['build', '--manifest-path', join(root, 'rust', 'Cargo.toml'), '-p', 'gtts-vm', '--bin', 'gtts_vm_bench'],
    { cwd: root, encoding: 'utf8' });
  if (r.status !== 0) throw new Error('cannot build gtts_vm_bench: ' + r.stderr);
  const built = join(root, 'rust', 'target', 'debug', 'gtts_vm_bench');
  if (!existsSync(built)) throw new Error('gtts_vm_bench missing after build');
  return built;
}

const bench = benchBinary();

function gttsInstructionCount(adcPath, entry) {
  const r = spawnSync(bench, [adcPath, '--fn', entry, '--iters', '2', '--warmup', '1', '--json'], {
    cwd: root, encoding: 'utf8', maxBuffer: 16 * 1024 * 1024,
  });
  if (r.status !== 0) throw new Error(`gtts_vm_bench failed for ${adcPath}: ${r.stderr || r.stdout}`);
  const j = JSON.parse(r.stdout);
  return { instructions: j.counts.instructions, deterministic: j.deterministic, result: j.result };
}

function runEngine(engine, adcPath, entry) {
  const r = spawnSync(runner, [adcPath, '--vm', engine, '--fn', entry, '--json'], {
    cwd: root, encoding: 'utf8', timeout: 30000,
  });
  let j = null;
  try { j = JSON.parse(r.stdout); } catch {}
  if (!j) return { available: true, ok: false, error: `bad json exit=${r.status}: ${(r.stderr || r.stdout).slice(0, 200)}` };
  if (j.error && /unsupported opcode/i.test(j.error.message || '')) {
    return { available: false, reason: 'readable_opcode_unsupported', error: j.error.message };
  }
  return { available: true, ok: r.status === 0, json: j };
}

function semantic(j) {
  return {
    state: j.state,
    result: j.result,
    error: j.error,
    nativeCalls: j.nativeCalls || [],
  };
}

function matchesExpect(expect, result) {
  if (!expect || !result) return false;
  if (expect.type === 'int') {
    if (result.t !== 'num' || result.kind !== 'int') return false;
    const want = BigInt.asUintN(32, BigInt(expect.value));
    return BigInt(result.bits) === want;
  }
  return true;
}

// Pass order is fixed and every pass is a named export.
check(JSON.stringify(PASS_NAMES) === JSON.stringify(spec.passOrder),
  `pass order mismatch: ${PASS_NAMES} vs ${spec.passOrder}`);
check(PASS_NAMES.length === 6, 'expected 6 passes');

// Direct IR check for jump_threading on a jump-to-jump chain and jump-to-next.
{
  const mod = {
    magic: 'ADCH', version: 12, versionText: '012', symbols: ['t'],
    root: {
      hasDebug: true, version: 12, source: 't', hasRest: false, params: [], captured: [],
      unknown: 0, stack: 4, local: 1, static: 0,
      instructions: [
        { line: 1, op: 0x0d, operands: { target: 1 } }, // JUMP 1
        { line: 1, op: 0x0d, operands: { target: 2 } }, // JUMP 2
        { line: 1, op: 0x0d, operands: { target: 3 } }, // JUMP 3
        { line: 1, op: 0x0c, operands: { val: 1 } },
        { line: 1, op: 0x37, operands: { mode: 1 } },
      ],
    },
  };
  const out = jumpThreading(mod);
  check(out !== mod, 'jump_threading must return a new module');
  check(mod.root.instructions.length === 5, 'passes must not mutate input IR');
  check(out.root.instructions.length === 2, `jump chain collapse expected 2 instructions, got ${out.root.instructions.length}`);
  check(out.root.instructions[0].op === 0x0c && out.root.instructions[1].op === 0x37,
    'jump chain collapse must leave the real instructions');
  // Switching a subset only runs that pass.
  const only = optimize(mod, { passes: ['jump_threading'] });
  check(only.root.instructions.length === 2, 'optimize subset jump_threading');
  let threw = false;
  try { optimize(mod, { passes: ['nope'] }); } catch { threw = true; }
  check(threw, 'unknown pass must throw');
}

// Exact mode ignores --opt completely.
{
  const hello = join(here, 'fixtures', 'hello.ts');
  const a = compile(hello, join(outDir, 'exact_off.adc'), 'off', 'exact');
  const b = compile(hello, join(outDir, 'exact_all.adc'), 'all', 'exact');
  check(Buffer.compare(a, b) === 0, 'exact mode must be byte-identical with --opt off/all');
}

let readableCompared = 0;
let readableSkipped = 0;

for (const fx of spec.fixtures) {
  const tsPath = join(here, 'opt', fx.file);
  const offPath = join(outDir, `${fx.name}.off.adc`);
  const allPath = join(outDir, `${fx.name}.all.adc`);
  const passPath = join(outDir, `${fx.name}.${fx.pass}.adc`);
  const offBytes = compile(tsPath, offPath, 'off');
  const offBytes2 = compile(tsPath, join(outDir, `${fx.name}.off2.adc`), 'off');
  const allBytes = compile(tsPath, allPath, 'all');
  const allBytes2 = compile(tsPath, join(outDir, `${fx.name}.all2.adc`), 'all');
  const passBytes = compile(tsPath, passPath, fx.pass);
  check(Buffer.compare(offBytes, offBytes2) === 0, `${fx.name}: unoptimised output deterministic`);
  check(Buffer.compare(allBytes, allBytes2) === 0, `${fx.name}: optimised output deterministic`);
  checkTargets(offBytes, `${fx.name}.off`);
  checkTargets(allBytes, `${fx.name}.all`);
  checkTargets(passBytes, `${fx.name}.${fx.pass}`);
  for (const [label, p] of [['off', offPath], ['all', allPath], [fx.pass, passPath]]) {
    const d = spawnSync('python3', [dump, p, '--stdout'], { cwd: root, encoding: 'utf8' });
    check(d.status === 0 && /gaps=0 overlaps=0 OK/.test(d.stdout), `${fx.name}.${label}: adc_dump audit failed: ${d.stderr}`);
  }
  const offCount = instructionCount(offBytes).count;
  const allCount = instructionCount(allBytes).count;
  const passCount = instructionCount(passBytes).count;
  check(allCount <= offCount, `${fx.name}: full optimiser grew instructions (${allCount} > ${offCount})`);
  check(passCount <= offCount, `${fx.name}: ${fx.pass} grew instructions (${passCount} > ${offCount})`);
  if (fx.hot) {
    check(allCount < offCount, `${fx.name}: hot fixture must shrink (${allCount} vs ${offCount})`);
    check(passCount < offCount, `${fx.name}: pass fixture ${fx.pass} must shrink (${passCount} vs ${offCount})`);
  }

  // gtts-vm deterministic instruction count (authoritative G6 gate).
  const offVm = gttsInstructionCount(offPath, fx.entry);
  const allVm = gttsInstructionCount(allPath, fx.entry);
  const passVm = gttsInstructionCount(passPath, fx.entry);
  check(offVm.deterministic && allVm.deterministic, `${fx.name}: gtts-vm counts deterministic`);
  check(allVm.instructions <= offVm.instructions, `${fx.name}: gtts-vm instructions grew ${allVm.instructions} > ${offVm.instructions}`);
  check(passVm.instructions <= offVm.instructions, `${fx.name}: ${fx.pass} gtts-vm instructions grew`);
  if (fx.hot) {
    check(allVm.instructions < offVm.instructions, `${fx.name}: hot fixture gtts-vm count not lower (${allVm.instructions} vs ${offVm.instructions})`);
    check(passVm.instructions < offVm.instructions, `${fx.name}: pass ${fx.pass} gtts-vm count not lower (${passVm.instructions} vs ${offVm.instructions})`);
  }

  // Run unoptimised and optimised on gtts and (when it supports the opcodes) readable.
  const runs = {
    gttsOff: runEngine('gtts', offPath, fx.entry),
    gttsAll: runEngine('gtts', allPath, fx.entry),
    gttsPass: runEngine('gtts', passPath, fx.entry),
  };
  check(runs.gttsOff.available && runs.gttsOff.ok, `${fx.name}: gtts unoptimised failed: ${JSON.stringify(runs.gttsOff.error || runs.gttsOff.json)}`);
  check(runs.gttsAll.available && runs.gttsAll.ok, `${fx.name}: gtts optimised failed: ${JSON.stringify(runs.gttsAll.error || runs.gttsAll.json)}`);
  check(runs.gttsPass.available && runs.gttsPass.ok, `${fx.name}: gtts ${fx.pass} failed`);
  if (runs.gttsOff.ok && runs.gttsAll.ok) {
    const a = semantic(runs.gttsOff.json);
    const b = semantic(runs.gttsAll.json);
    check(JSON.stringify(a) === JSON.stringify(b), `${fx.name}: gtts opt/unopt semantics differ`);
    check(a.state === 'done' && a.error === null, `${fx.name}: expected done/no error, got ${a.state}/${JSON.stringify(a.error)}`);
    check(matchesExpect(fx.expect, a.result), `${fx.name}: result mismatch ${JSON.stringify(a.result)} expected ${JSON.stringify(fx.expect)}`);
  }
  if (runs.gttsOff.ok && runs.gttsPass.ok) {
    check(JSON.stringify(semantic(runs.gttsOff.json)) === JSON.stringify(semantic(runs.gttsPass.json)),
      `${fx.name}: gtts unopt vs ${fx.pass} semantics differ`);
  }
  const readOff = runEngine('readable', offPath, fx.entry);
  const readAll = runEngine('readable', allPath, fx.entry);
  if (readOff.available && readAll.available) {
    if (runs.gttsAll.ok) {
      check(JSON.stringify(semantic(readAll.json)) === JSON.stringify(semantic(runs.gttsAll.json)),
        `${fx.name}: gtts vs readable optimised semantics differ`);
    }
    if (readOff.ok && readAll.ok) {
      check(JSON.stringify(semantic(readOff.json)) === JSON.stringify(semantic(readAll.json)),
        `${fx.name}: readable opt/unopt semantics differ`);
      readableCompared++;
    } else {
      readableSkipped++;
    }
  } else {
    readableSkipped++;
  }
}

console.log(`opt tests: fixtures=${spec.fixtures.length} checks=${checks} failures=${failures} readableCompared=${readableCompared} readableSkipped=${readableSkipped}`);
if (failures) process.exitCode = 1;
