// node tools/gtts/compiler/tests/splice.test.mjs (needs extracted/vol).
// Replacing single methods of a decompiled game script: everything else keeps its bytes.
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { emitModule, parseModule } from '../../../adhoc/lib/adc.mjs';
import { spliceMethods } from '../../../adhoc/lib/splice.mjs';

const root = resolve(fileURLToPath(import.meta.url), '../../../../..');
const adc = join(root, 'extracted/vol/projects/gt5m/option/option.adc');
const gtts = join(root, 'tools/gtts/gtts.mjs');
const tmp = mkdtempSync(join(tmpdir(), 'splice-'));
const json = (o) => JSON.stringify(o, (k, v) => (typeof v === 'bigint' ? v + 'n' : v));
const parse = (path) => parseModule(new Uint8Array(readFileSync(path)));

// Every method frame below `frame`, as [name, instruction]; `skip` leaves out what is inside those.
function* methods(frame, skip = []) {
  for (const ins of frame.instructions) {
    if (!ins.child) continue;
    yield [ins.operands.name, ins];
    if (!skip.includes(ins.operands.name)) yield* methods(ins.child, skip);
  }
}
const only = (module, name) => [...methods(module.root)].find(([n]) => n === name)[1].child;

// A doubled name ([x, x]) is looked up by name and cached in a static slot of its own frame.
function checkStatics(frame) {
  const slots = new Map();
  for (const ins of frame.instructions) {
    if (ins.child) checkStatics(ins.child);
    const { syms, idx } = ins.operands ?? {};
    if (!syms || syms.length < 2 || idx === undefined) continue;
    const key = syms.join('\0');
    for (const [other, slot] of slots) assert.ok(other === key || slot !== idx, `slot ${idx} holds ${other} and ${key}`);
    assert.ok(idx < frame.static, `slot ${idx} outside the frame's ${frame.static}`);
    slots.set(key, idx);
  }
}

try {
  const ts = join(tmp, 'option.ts');
  execFileSync('node', [gtts, 'decompile', adc, '-o', ts]);
  let source = readFileSync(ts, 'utf8');
  // One added call in a plain method, one in a method that uses `self`.
  const add = '  (__attr(general, "Opening::OptionMenu")).setIndex(context, (0 as int));\n';
  const inGeneral = '  (__attr(unit, "Torque::OptionMenu")).setIndex(context, option.unit_torque);\n';
  const inSound = '  self.suspend_sound_update = false;\n';
  // Code added before a method's jumps moves where they must land.
  const inApply = '  self.is_closing = true;\n  option = game_option();\n';
  assert.ok(source.includes(inGeneral) && source.includes(inSound) && source.includes(inApply));
  source = source.replace(inGeneral, inGeneral + add).replace(inSound, inSound + '  self.suspend_sound_update = false;\n')
    .replace(inApply, inApply + '  self.is_closing = true;\n');
  writeFileSync(ts, source);
  execFileSync('node', [gtts, 'build', ts, '-o', join(tmp, 'edited.adc')], { stdio: 'pipe' });

  const original = parse(adc);
  const names = ['reflectGeneral', 'reflectSound', 'applyAll'];
  const bytes = emitModule(spliceMethods(parse(adc), parse(join(tmp, 'edited.adc')), names));
  const spliced = parseModule(bytes);

  assert.deepEqual(spliced.symbols.slice(0, original.symbols.length), original.symbols, 'symbol order kept');
  const before = [...methods(original.root, names)], after = [...methods(spliced.root, names)];
  assert.equal(after.length, before.length);
  for (let i = 0; i < before.length; i++) {
    const [name, a] = before[i], b = after[i][1];
    if (names.includes(name)) continue;
    assert.equal(json({ ...b, child: { ...b.child, instructions: b.child.instructions.map((x) => ({ ...x, child: undefined })) } }),
      json({ ...a, child: { ...a.child, instructions: a.child.instructions.map((x) => ({ ...x, child: undefined })) } }), name);
  }
  const rootOnly = (m) => json({ ...m.root, instructions: m.root.instructions.map((x) => ({ ...x, child: undefined })) });
  assert.equal(rootOnly(spliced), rootOnly(original), 'the module body is untouched');

  let jumps = 0;
  for (const name of names) {
    const frame = only(spliced, name);
    assert.deepEqual(frame.params, only(original, name).params.map((p, i) => ({ name: p.name, index: i + 1 })), name);
    assert.equal(frame.source, only(original, name).source);
    assert.ok(frame.instructions.length > only(original, name).instructions.length, name + ' holds the added code');
    // Every instruction of the game's method is still there, unchanged, line numbers included.
    const strip = (x) => json({ ...x, operands: { ...x.operands, target: 0 } });
    const game = only(original, name).instructions;
    const at = []; // where each of the game's instructions is now
    frame.instructions.forEach((x, j) => { if (at.length < game.length && strip(x) === strip(game[at.length])) at.push(j); });
    assert.equal(at.length, game.length, `${name}: ${game.length - at.length} of the game's instructions were rewritten`);
    at.push(frame.instructions.length);
    // Each of its jumps still lands on the same instruction.
    for (const [i, x] of game.entries()) {
      const target = x.operands?.target;
      if (target === undefined) continue;
      assert.equal(frame.instructions[at[i]].operands.target, at[target], `${name}: jump at ${i}`);
      jumps++;
    }
    checkStatics(frame);
    // Lambdas inside a replaced method number their arguments like the game's do.
    for (const [, ins] of methods(frame)) {
      for (const [i, p] of ins.child.params.entries()) assert.equal(p.index, i + 1, name + ' lambda ' + p.name);
    }
  }
  assert.ok(jumps > 0, 'the methods replaced here jump');
  for (const ins of only(spliced, 'reflectSound').instructions) {
    if (ins.operands?.syms?.join() === 'self') assert.equal(ins.operands.idx, 0, 'self is slot 0');
  }

  const edited = () => parse(join(tmp, 'edited.adc'));
  assert.throws(() => spliceMethods(parse(adc), edited(), ['noSuchMethod']), /noSuchMethod: 0 in the original/);
  assert.throws(() => spliceMethods(parse(adc), edited(), ['initialize']), /initialize: \d+ in the original/);
  // A name many modules share is picked by the module it is defined in.
  assert.throws(() => spliceMethods(parse(adc), edited(), ['onActivate']), /onActivate: \d+ in the original/);
  const handler = 'Pane::Tab::Body::Misc::ScrollClip::space::Misc::Default::Button.onActivate';
  const swapped = parseModule(emitModule(spliceMethods(parse(adc), edited(), [handler])));
  // Only the stack size may be the compiler's, which asks for more.
  const code = (m) => JSON.stringify(m.root, (k, v) => (k === 'stack' ? undefined : typeof v === 'bigint' ? v + 'n' : v));
  assert.equal(code(swapped), code(parse(adc)), 'an unedited method stays the game\'s');
} finally {
  rmSync(tmp, { recursive: true, force: true });
}
console.log('ok');
