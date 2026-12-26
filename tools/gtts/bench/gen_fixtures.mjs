// Generates the synthetic canonical benchmark .adc fixtures for G5 using our
// own ADCH012 emitter (tools/adhoc/lib/{ir,adc}.mjs). Run from repo root.
import fs from 'node:fs';
import path from 'node:path';
import { createModuleIR, createFrame, createInstruction } from '../../adhoc/lib/ir.mjs';
import { emitModule } from '../../adhoc/lib/adc.mjs';

const OUT_DIR = 'tests/gtts/bench/fixtures';
fs.mkdirSync(OUT_DIR, { recursive: true });

const I = (op, operands = {}, extra = {}) => createInstruction({ op, operands, ...extra });
const vevalChain = (name) => I(0x26, { syms: [name, name], idx: 0 });
const vevalLocal = (name, idx) => I(0x26, { syms: [name], idx });
const vpushLocal = (name, idx) => I(0x24, { syms: [name], idx });
const int = (v) => I(0x0c, { val: v });
const str = (s) => I(0x1d, { str: s });
const ret = () => I(0x37, { mode: 1 });
const pop = () => I(0x36);
const assignPop = () => I(0x39);
const bin = (op) => I(0x05, { op });

function collect(frame, syms, seen = new Set()) {
  if (!frame || seen.has(frame)) return;
  seen.add(frame);
  if (frame.source) syms.add(frame.source);
  for (const p of frame.params || []) syms.add(p.name);
  for (const p of frame.captured || []) syms.add(p.name);
  for (const ins of frame.instructions || []) {
    const o = ins.operands || {};
    for (const k of ['sym', 'str', 'name', 'op', 'extra']) if (typeof o[k] === 'string') syms.add(o[k]);
    for (const k of ['syms', 'bases', 'mods']) if (Array.isArray(o[k])) o[k].forEach((s) => syms.add(s));
    if (ins.child) collect(ins.child, syms, seen);
  }
}

function makeModule(benchChild, source = 'bench.ts') {
  const root = createFrame({
    source,
    version: 12,
    hasRest: false,
    params: [],
    captured: [],
    unknown: 0,
    stack: 4,
    local: 1,
    static: 0,
    instructions: [I(0x0a, { name: 'bench' }, { child: benchChild })],
  });
  const syms = new Set();
  collect(root, syms);
  const ir = createModuleIR({ version: 12, symbols: [...syms], root });
  return emitModule(ir);
}

function writeFixture(name, bytes) {
  fs.writeFileSync(path.join(OUT_DIR, name + '.adc'), bytes);
  console.log('wrote', name + '.adc', bytes.length);
}

function simpleChild(instructions, { local = 1, stack = 16, params = [], captured = [], source = 'bench.ts' } = {}) {
  return createFrame({
    source,
    version: 12,
    hasRest: false,
    params: params.map(([n, i]) => [n, i]),
    captured: captured.map(([n, i]) => [n, i]),
    unknown: 0,
    stack,
    local,
    static: 0,
    instructions,
  });
}

// 1. empty/event callback
writeFixture('callback_empty', makeModule(simpleChild([int(0), ret()])));

// 2. arithmetic/branch loop: sum 1..20
{
  const ins = [
    int(20), vpushLocal('i', 0), assignPop(),
    int(0), vpushLocal('sum', 1), assignPop(),
  ];
  const loopStart = ins.length;
  ins.push(
    vevalLocal('sum', 1),
    vevalLocal('i', 0),
    bin('__add__'),
    vpushLocal('sum', 1),
    assignPop(),
    vevalLocal('i', 0),
    int(1),
    bin('__sub__'),
    vpushLocal('i', 0),
    assignPop(),
    vevalLocal('i', 0),
    int(0),
    bin('__gt__'),
    I(0x0e, { target: loopStart }), // JUMP_IF_TRUE
    vevalLocal('sum', 1),
    ret(),
  );
  writeFixture('arithmetic_loop', makeModule(simpleChild(ins, { local: 2, stack: 16 })));
}

// 3. calls/closures with a captured local x=3, closure called 6 times
{
  const closure = simpleChild(
    [vevalLocal('x', 0xffffffff), int(1), bin('__add__'), ret()],
    { local: 2, stack: 8, captured: [['x', 0xffffffff]] },
  );
  const ins = [
    int(3), vpushLocal('x', 0), assignPop(),
    vevalLocal('x', 0),
    I(0x28, {}, { child: closure }), // FUNCTION_CONST pops captured defaults
    vpushLocal('c', 1),
    assignPop(),
  ];
  for (let i = 0; i < 5; i++) {
    ins.push(vevalLocal('c', 1), I(0x06, { nargs: 0 }), pop());
  }
  ins.push(vevalLocal('c', 1), I(0x06, { nargs: 0 }), ret());
  writeFixture('calls_closures', makeModule(simpleChild(ins, { local: 2, stack: 16 })));
}

// 4. arrays/maps/strings
{
  const ins = [
    I(0x32, { count: 0 }),
    str('alpha'), I(0x33, {}),
    int(42), I(0x33, {}),
    vpushLocal('arr', 0), assignPop(),
    I(0x34, {}),
    str('k'), int(7), I(0x35, {}),
    vpushLocal('map', 1), assignPop(),
    str('x'), str('y'), bin('__add__'), pop(),
    vevalLocal('map', 1), I(0x25, { syms: ['k'] }),
    vevalLocal('arr', 0), int(1), I(0x3e, {}),
    bin('__add__'),
    ret(),
  ];
  writeFixture('arrays_maps_strings', makeModule(simpleChild(ins, { local: 2, stack: 24 })));
}

// 5. objects/methods: class Box with twice(n), instance, method called 5 times
{
  const twice = simpleChild([vevalLocal('n', 1), int(2), bin('__mul__'), ret()], {
    local: 2,
    stack: 8,
    params: [['n', 1]],
  });
  const ins = [
    I(0x07, { name: 'Box', bases: [] }),
    I(0x16, {}), // default value for twice's parameter n
    I(0x14, { name: 'twice' }, { child: twice }),
    I(0x31, { a: 0, b: 0 }), // LEAVE class scope
    vevalChain('Box'), I(0x06, { nargs: 0 }),
    vpushLocal('obj', 0), assignPop(),
  ];
  for (let i = 0; i < 4; i++) {
    ins.push(vevalLocal('obj', 0), I(0x25, { syms: ['twice'] }), int(5), I(0x06, { nargs: 1 }), pop());
  }
  ins.push(vevalLocal('obj', 0), I(0x25, { syms: ['twice'] }), int(5), I(0x06, { nargs: 1 }), ret());
  writeFixture('objects_methods', makeModule(simpleChild(ins, { local: 1, stack: 16 })));
}

// 6. error/catch path: native error caught by TRY_CATCH
{
  const ins = [
    I(0x20, { target: 3 }), // TRY_CATCH -> catch at pc 3
    vevalChain('bench_error'),
    I(0x06, { nargs: 0 }), // errors -> unwind to pc 3, pushes Exception
    int(99),
    ret(),
  ];
  writeFixture('error_catch', makeModule(simpleChild(ins, { local: 1, stack: 16 })));
}

// 7. native-heavy hook: 12 native calls
{
  const ins = [];
  for (let i = 0; i < 12; i++) {
    ins.push(vevalChain('bench_native'), int(1), I(0x06, { nargs: 1 }), pop());
  }
  ins.push(int(0), ret());
  writeFixture('native_heavy', makeModule(simpleChild(ins, { local: 1, stack: 16 })));
}

// 8. library-style native hook (synthetic probe names; real library examples attach in G3/G13)
{
  const ins = [
    vevalChain('gtts_events_on'), str('frame'), I(0x06, { nargs: 1 }), pop(),
    vevalChain('gtts_events_emit'), int(1), I(0x06, { nargs: 1 }), pop(),
    vevalChain('gtts_cars_current'), I(0x06, { nargs: 0 }), pop(),
    vevalChain('gtts_ui_hud_text'), str('hud'), int(2), I(0x06, { nargs: 2 }), pop(),
    vevalChain('gtts_gameplay_lap'), int(1), I(0x06, { nargs: 1 }), pop(),
    int(0), ret(),
  ];
  writeFixture('library_example', makeModule(simpleChild(ins, { local: 1, stack: 16 })));
}
