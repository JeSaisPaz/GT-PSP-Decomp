#!/usr/bin/env node
import { spawnSync } from 'node:child_process';
import { mkdtempSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, dirname, basename, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseModule } from '../../../adhoc/lib/adc.mjs';
import { embedAnnotation } from '../../../adhoc/lib/annotations.mjs';
import { walkFrames } from '../../../adhoc/lib/ir.mjs';
import { OPCODES } from '../../../adhoc/lib/opcodes.mjs';
import { MEMBERS, RESERVED } from '../members.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const root = resolve(here, '..', '..', '..', '..');
const cli = resolve(root, 'tools', 'gtts', 'gtts.mjs');
const dump = resolve(root, 'tools', 'adhoc', 'adc_dump.py');
const outDir = mkdtempSync(join(tmpdir(), 'gtts-build-'));

// The opcodes the game's mod loader accepts, read from its switch: a mod with any other is skipped.
const loader = readFileSync(join(root, 'runtime', 'mod', 'script_mods.cpp'), 'utf8');
const accepted = new Set([...loader.slice(loader.indexOf('void instruction('), loader.indexOf('default:', loader.indexOf('void instruction(')))
  .matchAll(/case (0x[0-9a-f]+)/g)].map((m) => Number(m[1])));
accepted.delete(0x0b);  // refused: an older compiler's build

// The compiler refuses at build what the loader would skip a mod for, so their member lists are one.
const listed = (name) => [...loader.slice(loader.indexOf(name), loader.indexOf('};', loader.indexOf(name))).matchAll(/"(\w+)"/g)]
  .map((m) => m[1]).sort().join(' ');

const expected = {
  hello: ['FUNCTION_DEFINE'],
  class_method: ['CLASS_DEFINE', 'METHOD_DEFINE', 'ATTRIBUTE_DEFINE'],
  closure: ['FUNCTION_CONST', 'VARIABLE_EVAL'],
  arrays_maps: ['ARRAY_CONST', 'ARRAY_PUSH', 'MAP_CONST', 'MAP_INSERT', 'ELEMENT_EVAL'],
  numerics: ['INT_CONST', 'LONG_CONST', 'ULONG_CONST', 'FLOAT_CONST', 'DOUBLE_CONST'],
  nil_void: ['NIL_CONST', 'VOID_CONST'],
  gtts_import: ['FUNCTION_DEFINE', 'FUNCTION_CONST', 'CALL'],
  held: ['ATTRIBUTE_EVAL', 'ATTRIBUTE_PUSH', 'ELEMENT_EVAL', 'ELEMENT_PUSH'],
  literals: ['ARRAY_CONST', 'ARRAY_PUSH', 'MAP_CONST'],
  classes: ['CLASS_DEFINE', 'ATTRIBUTE_DEFINE', 'ATTRIBUTE_PUSH'],
  objects: ['MAP_CONST', 'MAP_INSERT', 'ATTRIBUTE_EVAL', 'ATTRIBUTE_PUSH'],
};

function runCompile(input, output) {
  return spawnSync(process.execPath, [cli, 'build', input, '-o', output, '--json'], {
    cwd: root,
    encoding: 'utf8',
  });
}

function opcodeNames(bytes) {
  const ir = parseModule(bytes);
  const names = new Set();
  walkFrames(ir.root, (frame) => {
    for (const ins of frame.instructions) names.add(OPCODES[ins.op].name);
  });
  return names;
}

// Code for the game's VM: a gtts function is named by its full path (an IMPORT alias does not
// resolve inside a function), names in one frame get different cache slots (a shared one hands
// back the wrong object), and arguments count from 1 (0 is self).
function checkGameFrames(bytes) {
  walkFrames(parseModule(bytes).root, (frame) => {
    const slots = new Map();
    for (const ins of frame.instructions) {
      check(OPCODES[ins.op].name !== 'IMPORT', 'gtts_import: IMPORT emitted');
      const { syms, idx } = ins.operands;
      if (!syms || syms.length < 2) continue;
      if (syms[syms.length - 1] === 'mark') check(false, 'gtts_import: mark referenced by its alias');
      const key = syms[syms.length - 1];
      check(!slots.has(idx) || slots.get(idx) === key, 'gtts_import: slot ' + idx + ' holds ' + slots.get(idx) + ' and ' + key);
      slots.set(idx, key);
    }
    for (const param of frame.params) check(param.index >= 1, 'gtts_import: argument in slot ' + param.index);
  });
}

// The game's VM reads freed memory when a member or item is taken from a value that only its stack
// holds, so the base of each is read from a variable, a member or an item.
function checkHeld(bytes) {
  const holds = ['VARIABLE_EVAL', 'ATTRIBUTE_EVAL', 'ELEMENT_EVAL'];
  walkFrames(parseModule(bytes).root, (frame) => {
    const names = frame.instructions.map((ins) => OPCODES[ins.op].name).filter((n) => n !== 'SOURCE_FILE');
    names.forEach((name, i) => {
      const base = name.startsWith('ATTRIBUTE_') && name !== 'ATTRIBUTE_DEFINE' ? names[i - 1]
        : name.startsWith('ELEMENT_') ? names[i - 2] : null;
      if (base !== null) check(holds.includes(base), 'held: ' + name + ' of a value from ' + base);
    });
  });
}

// The game evaluates a field's default once, when the class is defined, so a default that makes
// something would be shared by every instance: at class level a field gets a constant only.
function checkFields(bytes) {
  walkFrames(parseModule(bytes).root, (frame) => {
    const names = frame.instructions.map((ins) => OPCODES[ins.op].name).filter((n) => n !== 'SOURCE_FILE');
    names.forEach((name, i) => {
      if (name === 'ATTRIBUTE_DEFINE') check(names[i - 1].endsWith('_CONST') && !/^(ARRAY|MAP|FUNCTION)_/.test(names[i - 1]),
        'classes: a field default from ' + names[i - 1]);
    });
  });
}

let failures = 0;
function check(cond, message) {
  if (!cond) {
    failures++;
    console.error('FAIL: ' + message);
  }
}

const fixtures = readdirSync(join(here, 'fixtures')).filter((n) => n.endsWith('.ts')).sort();
check(fixtures.length === 11, 'expected 11 fixtures, got ' + fixtures.length);
for (const file of fixtures) {
  const name = basename(file, '.ts');
  const input = join(here, 'fixtures', file);
  const out1 = join(outDir, name + '.1.adc');
  const out2 = join(outDir, name + '.2.adc');
  const r1 = runCompile(input, out1);
  const r2 = runCompile(input, out2);
  check(r1.status === 0, name + ': compile exit ' + r1.status + ' ' + r1.stderr);
  let json = null;
  try { json = JSON.parse(r1.stdout); } catch {}
  check(json && json.ok === true && Array.isArray(json.diagnostics), name + ': bad json');
  check(r2.status === 0, name + ': second compile failed');
  let bytes1 = null;
  let bytes2 = null;
  try {
    bytes1 = readFileSync(out1);
    bytes2 = readFileSync(out2);
  } catch (err) {
    check(false, name + ': missing output ' + err.message);
  }
  if (bytes1 && bytes2) {
    check(Buffer.compare(bytes1, bytes2) === 0, name + ': output not deterministic');
    const names = opcodeNames(new Uint8Array(bytes1));
    for (const op of expected[name] || []) {
      check(names.has(op), name + ': missing opcode ' + op);
    }
    walkFrames(parseModule(new Uint8Array(bytes1)).root, (frame) => {
      for (const ins of frame.instructions) {
        check(accepted.has(ins.op), name + ': the loader refuses ' + OPCODES[ins.op].name);
      }
    });
    if (name === 'gtts_import') checkGameFrames(new Uint8Array(bytes1));
    if (name === 'held') checkHeld(new Uint8Array(bytes1));
    if (name === 'classes') checkFields(new Uint8Array(bytes1));
    if (name === 'nil_void') check(names.has('NIL_CONST') && names.has('VOID_CONST'), name + ': nil/void opcodes');
    const d = spawnSync('python3', [dump, out1, '--stdout'], { cwd: root, encoding: 'utf8' });
    check(d.status === 0, name + ': adc_dump exit ' + d.status + ' ' + d.stderr);
    check(/gaps=0 overlaps=0 OK/.test(d.stdout), name + ': adc_dump audit failed');
  }
}

const unsupported = readdirSync(join(here, 'unsupported')).filter((n) => n.endsWith('.ts')).sort();
check(unsupported.length >= 5, 'expected at least 5 unsupported fixtures');
for (const file of unsupported) {
  const input = join(here, 'unsupported', file);
  const r = runCompile(input, join(outDir, 'reject.adc'));
  check(r.status === 1, file + ': expected exit 1, got ' + r.status);
  let json = null;
  try { json = JSON.parse(r.stdout); } catch {}
  check(json && json.ok === false && json.diagnostics.length > 0, file + ': bad diagnostics json');
  if (json) {
    for (const d of json.diagnostics) {
      check(typeof d.file === 'string' && d.file.length > 0, file + ': diagnostic missing file');
      check(Number.isInteger(d.line) && d.line >= 1, file + ': diagnostic missing line');
      check(Number.isInteger(d.col) && d.col >= 1, file + ': diagnostic missing col');
      check(typeof d.code === 'string' && d.code.length > 0, file + ': diagnostic missing code');
      check(typeof d.message === 'string' && d.message.length > 0, file + ': diagnostic missing message');
    }
  }
}

// What nests deeper than the compiler can follow is said, where it is.
{
  const input = join(outDir, 'nested.ts');
  writeFileSync(input, 'export function main(): void {\n  let a = 1;\n' + 'if (a) {'.repeat(3000) + '}'.repeat(3000) + '\n}\n');
  const { diagnostics } = JSON.parse(runCompile(input, join(outDir, 'reject.adc')).stdout);
  check(diagnostics[0].code === 'NESTED_TOO_DEEPLY' && diagnostics[0].line === 3, 'nested: ' + JSON.stringify(diagnostics[0]));
  // A long sum has no brackets: each + is inside the next.
  writeFileSync(input, 'export function main(): void {\n  const a = ' + Array(1500).fill('"x"').join(' + ') + ';\n}\n');
  const [sum] = JSON.parse(runCompile(input, join(outDir, 'reject.adc')).stdout).diagnostics;
  check(sum.code === 'NESTED_TOO_DEEPLY' && sum.message.includes('operators'), 'sum: ' + JSON.stringify(sum));
}

// An annotation of another script: that is told beside what the script itself is warned of. One whose jumps lead out of
// the code builds nothing.
{
  const build = (name, text) => {
    writeFileSync(join(outDir, name + '.ts'), text);
    const answer = JSON.parse(runCompile(join(outDir, name + '.ts'), join(outDir, name + '.adc')).stdout);
    return { ...answer, ir: answer.ok ? parseModule(new Uint8Array(readFileSync(join(outDir, name + '.adc')))) : null };
  };
  const text = `import { log } from 'gtts:devtools';
export function main(): void {
  let f = (a: number) => a + 1;
  log(String(f(1)));
  f = (a: number) => a + 2;
  if (f(2) > 3) log(String(f(3)));
}
`;
  const { ir, warnings } = build('annotated', text);
  check(warnings?.length === 1, 'annotated: ' + JSON.stringify(warnings));
  const other = build('other', 'export function main(): void {}\n').ir;
  const codes = (build('mismatch', embedAnnotation(text, other)).warnings ?? []).map((w) => w.code).join(' ');
  check(codes === 'ANNOTATION_MISMATCH CHANGED_FUNCTION', 'mismatch: ' + codes);
  walkFrames(ir.root, (frame) => {
    for (const ins of frame.instructions) if (ins.operands?.target !== undefined) ins.operands.target = 9999;
  });
  check(build('out_of_code', embedAnnotation(text, ir)).ok === false, 'an annotation led a jump out of the code');
}

for (const [loaderName, set] of [['kMembers[]', MEMBERS], ['kReserved[]', RESERVED]]) {
  check(listed(loaderName) === [...set].sort().join(' '), 'members.mjs differs from the loader in ' + loaderName);
}

console.log('gtts build fixtures=' + fixtures.length + ' unsupported=' + unsupported.length + ' failures=' + failures);
if (failures) process.exitCode = 1;
