// Puts the changes of an edited, rebuilt script into the original module. Only the named methods
// change, and inside them every instruction the edit left alone stays the original's (with its
// line, slots and encoding): a rebuild of a decompiled script cannot reproduce that layout.

function methods(frame, out = []) {
  for (const ins of frame.instructions) {
    if (!ins.child) continue;
    out.push(ins);
    methods(ins.child, out);
  }
  return out;
}

const MODULE = 21; // enters the module its symbols name

// The methods called `name`. "A::B.method" takes only the one the script defines in module A::B.
function named(root, name) {
  const dot = name.lastIndexOf('.');
  if (dot < 0) return methods(root).filter((i) => i.operands.name === name);
  let module;
  return root.instructions.filter((i) => {
    if (i.op === MODULE) module = i.operands.syms.at(-1);
    return i.child && module === name.slice(0, dot) && i.operands.name === name.slice(dot + 1);
  });
}

// What an instruction does, leaving out what differs between the game's compiler and ours.
function meaning(ins) {
  const { idx, target, ...operands } = ins.operands ?? {};
  return JSON.stringify([ins.op, operands, ins.child?.params, ins.child?.captured, ins.child?.instructions.map(meaning)],
    (k, v) => (typeof v === 'bigint' ? v + 'n' : v));
}

// Longest common subsequence: for each instruction of `b`, the matching index in `a` (or -1).
function match(a, b) {
  const ka = a.map(meaning), kb = b.map(meaning);
  const len = Array.from({ length: ka.length + 1 }, () => new Int32Array(kb.length + 1));
  for (let i = ka.length - 1; i >= 0; i--) {
    for (let j = kb.length - 1; j >= 0; j--) {
      len[i][j] = ka[i] === kb[j] ? len[i + 1][j + 1] + 1 : Math.max(len[i + 1][j], len[i][j + 1]);
    }
  }
  const from = new Array(kb.length).fill(-1);
  for (let i = 0, j = 0; i < ka.length && j < kb.length;) {
    if (ka[i] === kb[j]) from[j++] = i++;
    else if (len[i + 1][j] >= len[i][j + 1]) i++;
    else j++;
  }
  return from;
}

function setSource(frame, source) {
  frame.source = source;
  for (const ins of frame.instructions) if (ins.child) setSource(ins.child, source);
}

// The original frame with the edited one's added and removed instructions.
function merge(original, edited) {
  const from = match(original.instructions, edited.instructions);
  const locals = new Map(), statics = new Map();
  for (const [j, i] of from.entries()) {
    if (i < 0) continue;
    const { syms, idx } = original.instructions[i].operands ?? {};
    if (!syms || idx === undefined) continue;
    (syms.length > 1 ? statics : locals).set(syms.join('\0'), idx);
  }
  let local = original.local, next = original.static;
  const slot = (map, key, fresh) => {
    if (!map.has(key)) map.set(key, fresh());
    return map.get(key);
  };
  // Positions are the edited frame's, so its jump targets hold.
  const instructions = edited.instructions.map((ins, j) => {
    if (from[j] >= 0) {
      const kept = original.instructions[from[j]];
      if (ins.operands?.target === undefined) return kept;
      return { ...kept, operands: { ...kept.operands, target: ins.operands.target } };
    }
    if (ins.child) setSource(ins.child, original.source);
    const { syms, idx } = ins.operands ?? {};
    if (!syms || idx === undefined) return ins;
    const key = syms.join('\0');
    // Captured values count down from 0xffffffff and keep the compiler's index.
    if (idx > 0x7fffffff) return ins;
    ins.operands.idx = syms.length > 1 ? slot(statics, key, () => next++) : slot(locals, key, () => local++);
    return ins;
  });
  return { ...original, instructions, local, static: next, stack: Math.max(original.stack, edited.stack) };
}

// Changes `original` and returns it; `edited` is not reusable afterwards.
export function spliceMethods(original, edited, names) {
  for (const name of names) {
    const a = named(original.root, name), b = named(edited.root, name);
    if (a.length !== 1 || b.length !== 1) {
      throw new Error(`splice ${name}: ${a.length} in the original, ${b.length} in the edited module`);
    }
    a[0].child = merge(a[0].child, b[0].child);
  }
  original.symbols = [...new Set([...original.symbols, ...edited.symbols])];
  return original;
}
