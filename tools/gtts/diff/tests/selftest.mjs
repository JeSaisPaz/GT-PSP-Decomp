#!/usr/bin/env node
// G4 differential self-test: trace schema, reference verdicts, mutant detection,
// comparator CLI, coverage CFG/partition, gap registry validation and engine adapters.
import { readFileSync, writeFileSync, mkdtempSync, rmSync, mkdirSync, copyFileSync } from 'node:fs';
import { join, dirname, resolve } from 'node:path';
import { tmpdir } from 'node:os';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

import { compareTraces, traceSchemaErrors, TRACE_FORMAT } from '../compare.mjs';
import {
  analyzeScript,
  findScripts,
  reportScripts,
  validateGapRegistry,
  loadGapRegistry,
} from '../coverage.mjs';
import {
  buildReferenceTrace,
  buildPassingVariant,
  buildSchemaBadTrace,
  MUTANTS,
} from '../mutants/index.mjs';
import { adaptRunnerOutput, loadFixture, ensureModuleAdc, sha256File, readHarnessVersion } from '../engines/common.mjs';
import { runGttsFixture } from '../engines/gtts.mjs';
import { runReadableFixture } from '../engines/readable.mjs';
import { runModFixtures } from '../run.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const diffDir = resolve(here, '..');
const repoRoot = resolve(diffDir, '..', '..', '..');
const fakeRunner = join(here, 'fake_runner.mjs');
const tmp = mkdtempSync(join(tmpdir(), 'gtts-diff-selftest-'));

let failures = 0;
function check(cond, message) {
  if (!cond) {
    failures++;
    console.error('FAIL: ' + message);
  }
}
function section(name) {
  process.stdout.write(`[selftest] ${name}\n`);
}

// ---------------------------------------------------------------- 1. trace schema
section('trace schema');
const schema = JSON.parse(readFileSync(join(diffDir, 'trace_schema.json'), 'utf8'));
check(schema.$id === 'gtts-trace-v1', 'trace_schema.json $id');
check(schema.properties.traceFormat.const === TRACE_FORMAT, 'trace_schema traceFormat const');
for (const key of ['value', 'error', 'thread', 'frame', 'objectNode', 'nativeCall', 'event']) {
  check(schema.$defs[key], `trace_schema $defs.${key}`);
}
const base = buildReferenceTrace();
check(traceSchemaErrors(base).length === 0, 'reference trace validates against schema: ' + traceSchemaErrors(base).join('; '));
check(traceSchemaErrors(buildSchemaBadTrace()).length > 0, 'schema-bad trace rejected');
check(traceSchemaErrors(buildPassingVariant()).length === 0, 'passing variant validates against schema: ' + traceSchemaErrors(buildPassingVariant()).join('; '));

// ---------------------------------------------------------------- 2. reference verdicts + mutants
section('reference verdicts and mutants');
const expectedFile = JSON.parse(readFileSync(join(here, 'reference_expected.json'), 'utf8'));
const expectedByName = new Map(expectedFile.cases.map((c) => [c.name, c]));
check(expectedByName.size === expectedFile.cases.length, 'reference_expected has unique case names');
let referencePassed = 0;
let mutantsDetected = 0;
const mutantNames = new Set(MUTANTS.map((m) => m.name));
check(mutantNames.size === MUTANTS.length, 'mutant names unique');
for (const mu of MUTANTS) {
  check(expectedByName.has('base_vs_mutant_' + mu.name), 'reference_expected covers mutant ' + mu.name);
}
for (const exp of expectedFile.cases) {
  let actual;
  if (exp.name === 'base_vs_base') {
    actual = compareTraces(base, base);
  } else if (exp.name === 'base_vs_passing_variant') {
    actual = compareTraces(base, buildPassingVariant());
  } else if (exp.name === 'base_vs_schema_bad') {
    actual = compareTraces(base, buildSchemaBadTrace());
  } else if (exp.name.startsWith('base_vs_mutant_')) {
    const name = exp.name.slice('base_vs_mutant_'.length);
    const mu = MUTANTS.find((m) => m.name === name);
    if (!mu) {
      check(false, 'reference case has unknown mutant: ' + name);
      continue;
    }
    const t = JSON.parse(JSON.stringify(base));
    mu.build(t);
    actual = compareTraces(base, t);
  } else {
    check(false, 'unknown reference case: ' + exp.name);
    continue;
  }
  const verdictOk = actual.verdict === exp.verdict;
  const clausesOk = exp.clauses.every((c) => actual.clauses.includes(c));
  const failDetailOk = exp.verdict !== 'FAIL' || actual.mismatchCount > 0;
  check(verdictOk && clausesOk && failDetailOk,
    `${exp.name}: got ${actual.verdict} clauses=[${actual.clauses}] mismatches=${actual.mismatchCount}, expected ${exp.verdict} clauses=[${exp.clauses}]`);
  if (verdictOk && clausesOk && failDetailOk) {
    referencePassed++;
    if (exp.name.startsWith('base_vs_mutant_')) mutantsDetected++;
  }
}
check(mutantsDetected === MUTANTS.length, `all mutants detected (${mutantsDetected}/${MUTANTS.length})`);
check(referencePassed === expectedFile.cases.length, `reference verdicts matched (${referencePassed}/${expectedFile.cases.length})`);

// ---------------------------------------------------------------- 3. compare.mjs CLI
section('compare.mjs CLI');
const baseFile = join(tmp, 'base.json');
const mutantFile = join(tmp, 'mutant.json');
const schemaFile = join(tmp, 'schema_bad.json');
writeFileSync(baseFile, JSON.stringify(base));
const mutantTrace = JSON.parse(JSON.stringify(base));
MUTANTS.find((m) => m.name === 'wrong_stack_value').build(mutantTrace);
writeFileSync(mutantFile, JSON.stringify(mutantTrace));
writeFileSync(schemaFile, JSON.stringify(buildSchemaBadTrace()));
const compareCli = join(diffDir, 'compare.mjs');
let r = spawnSync(process.execPath, [compareCli, baseFile, baseFile, '--json'], { encoding: 'utf8' });
check(r.status === 0 && JSON.parse(r.stdout).verdict === 'PASS', 'compare CLI PASS exits 0');
r = spawnSync(process.execPath, [compareCli, baseFile, mutantFile, '--json'], { encoding: 'utf8' });
const cliFail = r.status === 1 ? JSON.parse(r.stdout) : null;
check(r.status === 1 && cliFail?.verdict === 'FAIL' && cliFail.clauses.includes('stack_frame'), 'compare CLI FAIL exits 1 with clause');
r = spawnSync(process.execPath, [compareCli, baseFile, schemaFile, '--json'], { encoding: 'utf8' });
check(r.status === 1 && JSON.parse(r.stdout).clauses.includes('schema'), 'compare CLI schema FAIL exits 1');
// meta mismatch is detected, and --ignore-meta skips it
const metaTrace = JSON.parse(JSON.stringify(base));
metaTrace.module.sha256 = 'b'.repeat(64);
const metaFile = join(tmp, 'meta.json');
writeFileSync(metaFile, JSON.stringify(metaTrace));
r = spawnSync(process.execPath, [compareCli, baseFile, metaFile, '--json'], { encoding: 'utf8' });
check(r.status === 1 && JSON.parse(r.stdout).clauses.includes('meta'), 'meta mismatch detected');
r = spawnSync(process.execPath, [compareCli, baseFile, metaFile, '--json', '--ignore-meta'], { encoding: 'utf8' });
check(r.status === 0 && JSON.parse(r.stdout).verdict === 'PASS', '--ignore-meta skips meta clause');

// ---------------------------------------------------------------- 4. coverage CFG
section('coverage CFG');
const baseDir = join(repoRoot, 'extracted', 'vol');
const scriptFiles = findScripts(baseDir);
check(scriptFiles.length === 71, `71 scripts found (got ${scriptFiles.length})`);
let totalBlocks = 0;
let totalInstr = 0;
let partitionOk = true;
let largest = { path: '', blocks: 0 };
for (const file of scriptFiles) {
  const script = analyzeScript(file, { baseDir });
  totalBlocks += script.blocks.length;
  totalInstr += script.instructionCount;
  if (script.blocks.length > largest.blocks) largest = { path: script.path, blocks: script.blocks.length };
  const byFrame = new Map();
  for (const b of script.blocks) {
    if (!byFrame.has(b.frame)) byFrame.set(b.frame, []);
    byFrame.get(b.frame).push(b);
  }
  const blockIds = new Set(script.blocks.map((b) => b.id));
  for (const frame of script.frames) {
    const blocks = (byFrame.get(frame.frame) || []).slice().sort((a, b) => a.start - b.start);
    if (frame.instructions === 0) {
      if (blocks.length !== 0) partitionOk = false;
      continue;
    }
    if (blocks.length === 0 || blocks[0].start !== 0 || blocks[blocks.length - 1].end !== frame.instructions - 1) {
      partitionOk = false;
      check(false, `${script.path} ${frame.frame}: blocks do not partition frame`);
    }
    let next = 0;
    for (const b of blocks) {
      if (b.start !== next || b.end < b.start) partitionOk = false;
      next = b.end + 1;
      for (const s of b.succ || []) if (!blockIds.has(s)) partitionOk = false;
    }
    if (next !== frame.instructions) {
      partitionOk = false;
      check(false, `${script.path} ${frame.frame}: partition end ${next} != ${frame.instructions}`);
    }
  }
}
check(partitionOk, 'basic blocks partition every frame of all 71 scripts');
check(totalInstr === 155903, `total instructions match codec audit (${totalInstr})`);
check(totalBlocks > 0, 'basic blocks computed');
const covReport = reportScripts({ baseDir });
check(covReport.summary.scripts === 71, 'coverage report scripts=71');
check(covReport.summary.blocks === totalBlocks, 'coverage report block total matches analysis');
check(covReport.schemaErrors.length === 0, 'coverage_gaps.json schema valid');
const registry = loadGapRegistry(join(diffDir, 'coverage_gaps.json'));
const badRegistry = JSON.parse(JSON.stringify(registry));
const someScript = covReport.scripts.find((s) => s.blocks > 0);
badRegistry.scripts[someScript.path] = {
  gaps: [{ frame: 'no-such-frame', start: 0, end: 0, reason: 'bogus' }],
};
check(validateGapRegistry(badRegistry, scriptFiles.map((f) => analyzeScript(f, { baseDir }))).length > 0,
  'gap registry validator rejects bogus gap');

// ---------------------------------------------------------------- 5. engine adapters
section('engine adapters');
const directFixture = join(repoRoot, 'tests', 'gtts', 'diff', 'fixtures', 'direct', 'boot_getOpeningMoviePath.json');
const { fixture: directFx } = loadFixture(directFixture);
const directAdc = ensureModuleAdc(directFx, directFixture);
const harnessVersion = readHarnessVersion();
check(/^\S+$/.test(harnessVersion), 'HARNESS_VERSION readable');
const adapted = adaptRunnerOutput(
  {
    ok: true,
    result: { t: 'num', kind: 'int', bits: '0x0000002a' },
    nativeCalls: [
      {
        id: '0x3838e8',
        fn: 'TestNative',
        argc: 1,
        args: [{ t: 'string', v: 'x' }],
        out: { t: 'num', kind: 'int', bits: '0x00000007' },
        ret: { t: 'num', kind: 'int', bits: '0x00000007' },
      },
    ],
  },
  { fixture: directFx, fixtureFile: directFixture, modulePath: directAdc, engine: 'readable', harnessVersion },
);
check(adapted.traceFormat === TRACE_FORMAT, 'plain runner JSON adapted to trace format');
check(traceSchemaErrors(adapted).length === 0, 'adapted trace validates: ' + traceSchemaErrors(adapted).join('; '));
check(adapted.events.length === 1 && adapted.events[0].nativeCalls.length === 1, 'adapted trace keeps native call sequence');
check(adapted.result.ok === true && adapted.result.value.bits === '0x0000002a', 'adapted trace keeps result');

// Direct fixture execution with the fake runner (gtts + readable must PASS).
const fxDir = join(tmp, 'fixtures');
mkdirSync(fxDir, { recursive: true });
const fakeFixture = join(fxDir, 'fake_direct.json');
writeFileSync(fakeFixture, JSON.stringify({
  fixtureFormat: 'gtts-fixture-v1',
  name: 'fake_direct',
  kind: 'direct',
  module: 'extracted/vol/projects/gt5m/boot/boot.adc',
  entry: { frame: 'root/26:FUNCTION_DEFINE', name: 'getOpeningMoviePath' },
  args: [{ t: 'nil' }],
  natives: [],
}));
const gRes = runGttsFixture(fakeFixture, { runner: fakeRunner });
check(gRes.available && gRes.ok && gRes.trace?.traceFormat === TRACE_FORMAT, 'gtts adapter runs fake runner');
const rRes = runReadableFixture(fakeFixture, { runner: fakeRunner });
check(rRes.available && rRes.ok && rRes.trace?.traceFormat === TRACE_FORMAT, 'readable adapter runs fake runner');
const same = compareTraces(gRes.trace, rRes.trace);
check(same.verdict === 'PASS', 'gtts vs readable fake traces PASS: ' + JSON.stringify(same.mismatches.slice(0, 2)));
process.env.GT_FAKE_MUTANT = 'wrong_stack_value';
const rMut = runReadableFixture(fakeFixture, { runner: fakeRunner });
delete process.env.GT_FAKE_MUTANT;
const mutCmp = compareTraces(gRes.trace, rMut.trace);
check(mutCmp.verdict === 'FAIL' && mutCmp.clauses.includes('stack_frame'), 'mutant detected through readable adapter: ' + JSON.stringify(mutCmp.clauses));

// run.mjs mod-fixtures suite with fake runner (full fixture corpus).
const suiteTmpDir = join(tmp, 'suite-fixtures');
mkdirSync(suiteTmpDir, { recursive: true });
copyFileSync(fakeFixture, join(suiteTmpDir, 'fake_direct.json'));
const suite = runModFixtures({ runner: fakeRunner, fixturesDir: suiteTmpDir });
check(suite.fixtures === 1 && suite.fixturesExecuted === 1 && suite.mismatches === 0 && suite.status === 'executed',
  'runModFixtures executes and compares with fake runner: ' + JSON.stringify({ status: suite.status, fixtures: suite.fixtures, mismatches: suite.mismatches }));

// Real fixture set: verify mod fixture compile + fake runner comparison over all fixtures.
const allSuite = runModFixtures({ runner: fakeRunner });
check(allSuite.fixtures >= 8 && allSuite.mismatches === 0 && allSuite.status === 'executed',
  `all fixtures execute and compare: fixtures=${allSuite.fixtures} mismatches=${allSuite.mismatches} status=${allSuite.status}`);

rmSync(tmp, { recursive: true, force: true });

process.stdout.write(
  `selftest ${failures === 0 ? 'PASS' : 'FAIL'}: reference=${referencePassed}/${expectedFile.cases.length} mutants=${mutantsDetected}/${MUTANTS.length} coverage=71/71 scripts blocks=${totalBlocks} instructions=${totalInstr} fixtures=${allSuite.fixtures}\n`,
);
process.exitCode = failures === 0 ? 0 : 1;
