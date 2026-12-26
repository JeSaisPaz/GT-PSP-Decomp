// mod.mjs OUT_DIR: writes OUT_DIR/GT.VOL/... , a copy of two game scripts in which Single Player's OK
// takes its track and its four cars from integer constants, so sweep.py can pick them in guest RAM.
//   constants 0x5a170001..3: opponents (car list index), 4: the player's car, 5: the track (course list index)
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseModule, emitModule } from '../../adhoc/lib/adc.mjs';
import { childFrameOf, walkFrames } from '../../adhoc/lib/ir.mjs';
import { OPCODE_BY_NAME } from '../../adhoc/lib/opcodes.mjs';

const repo = resolve(dirname(fileURLToPath(import.meta.url)), '../../..');
const outDir = process.argv[2];
const MAGIC = 0x5a170001;
const ins = (name, operands = {}) => ({ line: 1, op: OPCODE_BY_NAME.get(name).op, operands, child: null });
const OP = (name) => OPCODE_BY_NAME.get(name).op;

function edit(path, change) {
  const ir = parseModule(new Uint8Array(readFileSync(resolve(repo, 'extracted/vol', path))));
  change(ir);
  const out = resolve(outDir, 'GT.VOL', path);
  mkdirSync(dirname(out), { recursive: true });
  writeFileSync(out, emitModule(ir));
}

// Insert before instruction `at`; a jump to `at` runs the inserted code too.
function insert(frame, at, code) {
  for (const x of frame.instructions)
    if (x.operands && 'target' in x.operands && x.operands.target > at) x.operands.target += code.length;
  frame.instructions.splice(at, 0, ...code);
}

edit('projects/gt5m/arcade/arcade.adc', (ir) => {
  let frame;
  walkFrames(ir.root, (f) => {
    if (f.instructions.some((x) => x.operands?.syms?.includes('main::GamePlan::createSingleRace'))) frame = f;
  });
  const slots = new Map();
  for (const x of frame.instructions)
    if (x.op === OP('VARIABLE_EVAL') || x.op === OP('VARIABLE_PUSH')) slots.set(x.operands.syms.join('|'), x.operands.idx);
  const global = (name) => {
    const syms = [...name.split('::'), name];
    const key = syms.join('|');
    if (!slots.has(key)) slots.set(key, frame.static++);
    for (const s of syms) if (!ir.symbols.includes(s)) ir.symbols.push(s);
    return ins('VARIABLE_EVAL', { syms, idx: slots.get(key) });
  };
  const local = (name, op = 'VARIABLE_EVAL') => ins(op, { syms: [name], idx: slots.get(name) });
  const attr = (name, op = 'ATTRIBUTE_EVAL') => {
    if (!ir.symbols.includes(name)) ir.symbols.push(name);
    return ins(op, { syms: [name] });
  };
  const int = (val) => ins('INT_CONST', { val });
  const context = () => [ins('VARIABLE_EVAL', { syms: ['game_context', 'game_context'], idx: slots.get('game_context|game_context') }),
    ins('CALL', { nargs: 0 })];
  const pick = (list, n) => [global(`main::gtengine::MSpecDB::${list}`), ins('CALL', { nargs: 0 }), int(MAGIC + n),
    ins('ELEMENT_EVAL')];

  // After `car = ...`: car = MCarParameter(codes[4]); game_context().setCar(car); game_context().course = courses[5]
  const car = frame.instructions.findIndex((x) => x.op === OP('VARIABLE_PUSH') && x.operands.syms[0] === 'car') + 2;
  insert(frame, car, [
    global('main::gtengine::MCarParameter'), ...pick('getCarCodeList', 3), ins('CALL', { nargs: 1 }),
    local('car', 'VARIABLE_PUSH'), ins('ASSIGN_POP'),
    ...context(), attr('setCar'), local('car'), ins('CALL', { nargs: 1 }), ins('POP'),
    ...pick('getCourseCodeList', 4), ...context(), attr('course', 'ATTRIBUTE_PUSH'), ins('ASSIGN_POP'),
  ]);

  // Before `if (option.arcade_time_limit > 0)`: gp.events[0].entry_set.entry_generate.cars = [three opponents]
  const limit = frame.instructions.findIndex((x) => x.operands?.syms?.[0] === 'arcade_time_limit') - 1;
  insert(frame, limit, [
    ins('ARRAY_CONST', { count: 0 }),
    ...[0, 1, 2].flatMap((n) => [global('main::gtengine::MCarThin'), ...pick('getCarCodeList', n), int(0),
      ins('CALL', { nargs: 2 }), ins('ARRAY_PUSH')]),
    local('gp'), attr('events'), int(0), ins('ELEMENT_EVAL'), attr('entry_set'), attr('entry_generate'),
    attr('cars', 'ATTRIBUTE_PUSH'), ins('ASSIGN_POP'),
  ]);
  frame.stack = Math.max(frame.stack, 16);
});

edit('scripts/gt5m/util/GamePlanImpl.adc', (ir) => {
  let frame;
  walkFrames(ir.root, (f) => {
    for (const x of f.instructions)
      if (childFrameOf(x) && JSON.stringify(x.operands).includes('"generateEntry_ENEMY_LIST"')) frame = childFrameOf(x);
  });
  // return entry_generate.cars instead of drawing opponents from the list of the player's class
  const idx = frame.params.find((p) => p.name === 'entry_generate').index;
  insert(frame, 0, [ins('VARIABLE_EVAL', { syms: ['entry_generate'], idx }), ins('ATTRIBUTE_EVAL', { syms: ['cars'] }),
    ins('SET_STATE', { mode: 1 })]);
});
