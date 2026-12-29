// Constant folding and constant-condition folding.
// Only folds operations whose result is provably identical to the VM's operator
// implementation (wrapping i32 arithmetic, comparisons, string concat/compare,
// bool/nil equality). Floating point, division by zero, shifts and mixed-kind
// coercions are intentionally left to the VM.
import {
  cloneModule, constTruthy, constantInfo, getTarget, opCode, opName,
  remapInstructionTargets, targetSet, toI32, toI32Bits, walkFrames,
} from './helpers.mjs';

function intBinary(op, a, b) {
  const ba = BigInt(a);
  const bb = BigInt(b);
  const wrap = (v) => Number(BigInt.asIntN(32, v));
  switch (op) {
    case '__add__': return { kind: 'int', value: wrap(ba + bb) };
    case '__sub__': return { kind: 'int', value: wrap(ba - bb) };
    case '__mul__': return { kind: 'int', value: wrap(ba * bb) };
    case '__and__': return { kind: 'int', value: wrap(ba & bb) };
    case '__or__': return { kind: 'int', value: wrap(ba | bb) };
    case '__xor__': return { kind: 'int', value: wrap(ba ^ bb) };
    case '__div__':
      if (b === 0) return null;
      return { kind: 'int', value: wrap(ba / bb) };
    case '__mod__':
      if (b === 0) return null;
      return { kind: 'int', value: wrap(ba % bb) };
    case '__lt__': return { kind: 'bool', value: a < b };
    case '__le__': return { kind: 'bool', value: a <= b };
    case '__gt__': return { kind: 'bool', value: a > b };
    case '__ge__': return { kind: 'bool', value: a >= b };
    case '__eq__': return { kind: 'bool', value: a === b };
    case '__ne__': return { kind: 'bool', value: a !== b };
    default: return null;
  }
}

function binaryFold(op, left, right) {
  if (!left || !right) return null;
  if (left.kind === 'int' && right.kind === 'int') return intBinary(op, left.value, right.value);
  if (left.kind === 'bool' && right.kind === 'bool') {
    if (op === '__eq__') return { kind: 'bool', value: left.value === right.value };
    if (op === '__ne__') return { kind: 'bool', value: left.value !== right.value };
    return null;
  }
  if (left.kind === 'string' && right.kind === 'string') {
    if (op === '__add__') {
      const v = left.value + right.value;
      if (!/^[\x00-\x7f]*$/.test(v)) return null;
      return { kind: 'string', value: v };
    }
    if (op === '__eq__') return { kind: 'bool', value: left.value === right.value };
    if (op === '__ne__') return { kind: 'bool', value: left.value !== right.value };
    if (/^[\x00-\x7f]*$/.test(left.value) && /^[\x00-\x7f]*$/.test(right.value)) {
      if (op === '__lt__') return { kind: 'bool', value: left.value < right.value };
      if (op === '__le__') return { kind: 'bool', value: left.value <= right.value };
      if (op === '__gt__') return { kind: 'bool', value: left.value > right.value };
      if (op === '__ge__') return { kind: 'bool', value: left.value >= right.value };
    }
    return null;
  }
  if (left.kind === 'nil' && right.kind === 'nil') {
    if (op === '__eq__') return { kind: 'bool', value: true };
    if (op === '__ne__') return { kind: 'bool', value: false };
  }
  return null;
}

function unaryFold(op, value) {
  if (!value) return null;
  if (op === '__not__') {
    const truthy = constTruthy(value);
    if (truthy === null) return null;
    return { kind: 'bool', value: !truthy };
  }
  if (value.kind === 'int') {
    if (op === '__uminus__') return { kind: 'int', value: toI32(-BigInt(value.value)) };
    if (op === '__invert__') return { kind: 'int', value: toI32(~BigInt(value.value)) };
  }
  if (value.kind === 'bool' && op === '__uminus__') {
    return { kind: 'int', value: value.value ? -1 : 0 };
  }
  return null;
}

function makeConstIns(info, line) {
  if (info.kind === 'int') return { line, op: opCode('INT_CONST'), operands: { val: toI32Bits(info.value) } };
  if (info.kind === 'bool') return { line, op: opCode('BOOL_CONST'), operands: { val: info.value ? 1 : 0 } };
  if (info.kind === 'string') return { line, op: opCode('STRING_CONST'), operands: { str: info.value } };
  if (info.kind === 'nil') return { line, op: opCode('NIL_CONST'), operands: {} };
  return null;
}

// What the end of `out` folds to: [how many of its instructions, what stands for them], or null.
function foldEnd(out, targets) {
  const last = out[out.length - 1];
  const left = out[out.length - 2];
  if (!left || targets.has(last.at)) return null;  // jumped to: something else may be on the stack
  const name = opName(last.ins);
  const line = last.ins.line || left.ins.line;
  const value = constantInfo(left.ins);
  if (!value) return null;
  // const A ; const B ; BINARY_OPERATOR op
  if (name === 'BINARY_OPERATOR') {
    const first = out[out.length - 3];
    const folded = first && !targets.has(left.at) && binaryFold(String(last.ins.operands.op ?? ''), constantInfo(first.ins), value);
    return folded ? [3, [makeConstIns(folded, last.ins.line || first.ins.line || left.ins.line)]] : null;
  }
  // const A ; UNARY_OPERATOR op
  if (name === 'UNARY_OPERATOR') {
    const folded = unaryFold(String(last.ins.operands.op ?? ''), value);
    return folded ? [2, [makeConstIns(folded, line)]] : null;
  }
  // const cond ; JUMP_IF_FALSE/TRUE target  (AND/OR short-circuit forms)
  const truthy = constTruthy(value);
  if (truthy === null || !['JUMP_IF_FALSE', 'JUMP_IF_TRUE', 'LOGICAL_AND', 'LOGICAL_OR'].includes(name)) return null;
  // Never taken: the condition has no side effects, so both go.
  if (truthy === (name === 'JUMP_IF_FALSE' || name === 'LOGICAL_AND')) return [2, []];
  const jump = { line, op: opCode('JUMP'), operands: { target: getTarget(last.ins) } };
  if (name.startsWith('JUMP')) return [2, [jump]];
  return [2, [{ line: left.ins.line, op: opCode('BOOL_CONST'), operands: { val: name === 'LOGICAL_OR' ? 1 : 0 } }, jump]];
}

// One pass from the start to the end; what a fold gives is looked at again with what stands before it. True when
// something was folded: a jump that is gone may free more.
function foldOnce(frame) {
  const old = frame.instructions;
  const targets = targetSet(frame);
  const out = [];  // each with the index of the first instruction it stands for
  let changed = false;
  for (let i = 0; i < old.length; i++) {
    out.push({ ins: old[i], at: i });
    for (let folded; (folded = foldEnd(out, targets));) {
      const [count, made] = folded;
      const { at } = out[out.length - count];
      out.length -= count;
      // The last one keeps its own place, so that two never share one.
      made.forEach((ins, k) => out.push({ ins, at: k ? i : at }));
      // Who jumped to what is gone arrives at the next one.
      if (!made.length && targets.has(at)) targets.add(i + 1);
      changed = true;
    }
  }
  if (!changed) return false;
  frame.instructions = out.map(({ ins }) => ins);
  const place = [];
  for (let k = 0, n = 0; k <= old.length; k++) {
    while (n < out.length && out[n].at < k) n++;
    place[k] = n;
  }
  for (const ins of frame.instructions) remapInstructionTargets(ins, (target) => place[Math.min(target, old.length)]);
  return true;
}

function foldFrame(frame) {
  while (foldOnce(frame));
}

export default function constFold(ir) {
  const out = cloneModule(ir);
  walkFrames(out.root, foldFrame);
  return out;
}
