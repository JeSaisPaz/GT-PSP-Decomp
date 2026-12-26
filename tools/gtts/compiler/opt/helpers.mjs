// Shared ModuleIR helpers for the G6 mod-mode optimiser.
// All transformations are deterministic and keep absolute jump targets and line
// metadata in the original coordinate space during a splice, then remap them.
import { OPCODE_BY_NAME, OPCODE_BY_VALUE } from '../../../adhoc/lib/opcodes.mjs';
import { CHILD_FRAME_OPS } from '../../../adhoc/lib/ir.mjs';

export function opName(ins) {
  const entry = OPCODE_BY_VALUE.get(ins.op);
  return entry ? entry.name : null;
}

export function opCode(name) {
  const entry = OPCODE_BY_NAME.get(name);
  if (!entry) throw new Error('unknown opcode name ' + name);
  return entry.op;
}

export function cloneValue(value) {
  if (typeof value === 'bigint') return value;
  if (Array.isArray(value)) return value.map(cloneValue);
  if (value && typeof value === 'object') {
    const out = {};
    for (const key of Object.keys(value)) out[key] = cloneValue(value[key]);
    return out;
  }
  return value;
}

export function cloneInstruction(ins) {
  const out = { line: ins.line ?? 0, op: ins.op, operands: cloneValue(ins.operands ?? {}) };
  if (ins.child) out.child = cloneFrame(ins.child);
  return out;
}

export function cloneFrame(frame) {
  return {
    ...frame,
    params: (frame.params || []).map((p) => ({ ...p })),
    captured: (frame.captured || []).map((p) => ({ ...p })),
    instructions: (frame.instructions || []).map(cloneInstruction),
  };
}

export function cloneModule(ir) {
  return {
    ...ir,
    symbols: [...(ir.symbols || [])],
    root: cloneFrame(ir.root),
  };
}

export function walkFrames(frame, fn) {
  fn(frame);
  for (const ins of frame.instructions || []) {
    if (ins.child) walkFrames(ins.child, fn);
  }
}

export const TARGET_OPS = new Set([
  'JUMP',
  'JUMP_IF_TRUE',
  'JUMP_IF_FALSE',
  'LOGICAL_AND',
  'LOGICAL_OR',
  'LOGICAL_AND_OLD',
  'LOGICAL_OR_OLD',
  'TRY_CATCH',
]);

export function hasTarget(ins) {
  const name = opName(ins);
  return name !== null && TARGET_OPS.has(name) && ins.operands && ins.operands.target !== undefined;
}

export function getTarget(ins) {
  return Number(ins.operands.target) >>> 0;
}

export function setTarget(ins, target) {
  if (ins.operands && ins.operands.target !== undefined) {
    ins.operands.target = Number(target) >>> 0;
  }
}

export function targetSet(frame) {
  const out = new Set();
  for (const ins of frame.instructions || []) {
    if (hasTarget(ins)) out.add(getTarget(ins));
  }
  return out;
}

export function remapInstructionTargets(ins, mapFn) {
  if (hasTarget(ins)) setTarget(ins, mapFn(getTarget(ins)));
  if (ins.child) {
    // Child frames have their own instruction index space; nothing to remap here.
  }
}

// Replace frame.instructions[start .. start+deleteCount) with replacements.
// Any `target` operand in kept or replacement instructions is interpreted in the
// old instruction coordinate space and remapped to the new list.
export function spliceInstructions(frame, start, deleteCount, replacements = []) {
  const old = frame.instructions;
  const out = [];
  const map = new Array(old.length + 1).fill(0);
  let i = 0;
  while (i < start && i < old.length) {
    map[i] = out.length;
    out.push(old[i]);
    i++;
  }
  const replStart = out.length;
  const clonedRepl = replacements.map(cloneInstruction);
  out.push(...clonedRepl);
  const delEnd = Math.min(old.length, start + deleteCount);
  for (let k = start; k < delEnd; k++) {
    map[k] = replStart + Math.min(k - start, clonedRepl.length);
  }
  i = delEnd;
  while (i < old.length) {
    map[i] = out.length;
    out.push(old[i]);
    i++;
  }
  map[old.length] = out.length;
  const delta = clonedRepl.length - (delEnd - Math.min(start, old.length));
  const mapTarget = (t) => {
    const n = Number(t);
    if (!Number.isFinite(n) || n < 0) return 0;
    if (n <= old.length) return map[n];
    return Math.max(0, n + delta);
  };
  for (const ins of out) remapInstructionTargets(ins, mapTarget);
  frame.instructions = out;
}

export function deleteInstruction(frame, index) {
  spliceInstructions(frame, index, 1, []);
}

export function keepInstructions(frame, keepFn) {
  const old = frame.instructions;
  const out = [];
  const map = new Array(old.length + 1).fill(0);
  let ni = 0;
  for (let i = 0; i < old.length; i++) {
    map[i] = ni;
    if (keepFn(old[i], i)) {
      out.push(old[i]);
      ni++;
    }
  }
  map[old.length] = ni;
  const mapTarget = (t) => {
    const n = Number(t);
    if (!Number.isFinite(n) || n < 0) return 0;
    if (n <= old.length) return map[n];
    return ni;
  };
  for (const ins of out) remapInstructionTargets(ins, mapTarget);
  frame.instructions = out;
}

export const CONST_PUSH_OPS = new Set([
  'NIL_CONST',
  'BOOL_CONST',
  'INT_CONST',
  'UINT_CONST',
  'LONG_CONST',
  'ULONG_CONST',
  'FLOAT_CONST',
  'DOUBLE_CONST',
  'STRING_CONST',
  'SYMBOL_CONST',
]);

export function isConstPush(ins) {
  const name = opName(ins);
  return name !== null && CONST_PUSH_OPS.has(name);
}

export function toI32(value) {
  const v = typeof value === 'bigint' ? value : BigInt(Number(value) | 0);
  return Number(BigInt.asIntN(32, v));
}

export function toI32Bits(value) {
  const v = typeof value === 'bigint' ? value : BigInt(Number(value));
  return Number(BigInt.asUintN(32, BigInt.asIntN(32, v)));
}

export function constTruthy(info) {
  if (!info) return null;
  switch (info.kind) {
    case 'nil': return false;
    case 'bool': return info.value;
    case 'int': return info.value !== 0;
    case 'string': return info.value.length > 0;
    default: return null;
  }
}

export function constantInfo(ins) {
  const name = opName(ins);
  if (name === 'NIL_CONST') return { kind: 'nil', value: null };
  if (name === 'BOOL_CONST') return { kind: 'bool', value: Number(ins.operands.val) !== 0 };
  if (name === 'INT_CONST') return { kind: 'int', value: toI32(ins.operands.val) };
  if (name === 'STRING_CONST') return { kind: 'string', value: String(ins.operands.str ?? '') };
  return null;
}

export function frameHasChildOps(frame) {
  return (frame.instructions || []).some((ins) => CHILD_FRAME_OPS.has(ins.op));
}

// Rebuild ir.symbols so optimizer-created strings/symbols (e.g. folded string
// constants) exist in the module symbol table before emitModule runs. Existing
// symbol order is preserved; new names are appended deterministically.
export function ensureSymbols(ir) {
  const symbols = Array.isArray(ir.symbols) ? [...ir.symbols] : [];
  const seen = new Set(symbols);
  const add = (value) => {
    if (typeof value !== 'string') return;
    if (!seen.has(value)) {
      seen.add(value);
      symbols.push(value);
    }
  };
  const visitValue = (value) => {
    if (typeof value === 'string') add(value);
    else if (Array.isArray(value)) value.forEach(visitValue);
    else if (value && typeof value === 'object') {
      for (const key of Object.keys(value)) {
        if (typeof value[key] === 'string') add(value[key]);
        else if (Array.isArray(value[key])) value[key].forEach(visitValue);
      }
    }
  };
  walkFrames(ir.root, (frame) => {
    add(frame.source);
    for (const p of frame.params || []) add(p.name);
    for (const p of frame.captured || []) add(p.name);
    for (const ins of frame.instructions || []) visitValue(ins.operands);
  });
  ir.symbols = symbols;
  return ir;
}
