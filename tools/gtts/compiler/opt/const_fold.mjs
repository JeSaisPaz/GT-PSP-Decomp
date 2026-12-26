// Constant folding and constant-condition folding.
// Only folds operations whose result is provably identical to the VM's operator
// implementation (wrapping i32 arithmetic, comparisons, string concat/compare,
// bool/nil equality). Floating point, division by zero, shifts and mixed-kind
// coercions are intentionally left to the VM.
import {
  cloneModule, constTruthy, constantInfo, getTarget, hasTarget, opCode, opName,
  spliceInstructions, targetSet, toI32, toI32Bits, walkFrames,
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

function foldFrame(frame) {
  for (const ins of frame.instructions) {
    if (ins.child) foldFrame(ins.child);
  }
  let changed = true;
  let guard = 0;
  while (changed && guard++ < 10000) {
    changed = false;
    const ins = frame.instructions;
    const targets = targetSet(frame);
    const n = ins.length;
    for (let i = 0; i < n; i++) {
      const name = opName(ins[i]);
      // const A ; const B ; BINARY_OPERATOR op
      if (i + 2 < n && opName(ins[i + 2]) === 'BINARY_OPERATOR' &&
          !targets.has(i + 1) && !targets.has(i + 2)) {
        const left = constantInfo(ins[i]);
        const right = constantInfo(ins[i + 1]);
        const folded = left && right ? binaryFold(String(ins[i + 2].operands.op ?? ''), left, right) : null;
        if (folded) {
          const line = ins[i + 2].line || ins[i].line || ins[i + 1].line;
          spliceInstructions(frame, i, 3, [makeConstIns(folded, line)]);
          changed = true;
          break;
        }
      }
      // const A ; UNARY_OPERATOR op
      if (i + 1 < n && opName(ins[i + 1]) === 'UNARY_OPERATOR' && !targets.has(i + 1)) {
        const value = constantInfo(ins[i]);
        const folded = value ? unaryFold(String(ins[i + 1].operands.op ?? ''), value) : null;
        if (folded) {
          const line = ins[i + 1].line || ins[i].line;
          spliceInstructions(frame, i, 2, [makeConstIns(folded, line)]);
          changed = true;
          break;
        }
      }
      // const cond ; JUMP_IF_FALSE/TRUE target  (AND/OR short-circuit forms)
      if (i + 1 < n && !targets.has(i + 1)) {
        const jumpName = opName(ins[i + 1]);
        const value = constantInfo(ins[i]);
        if (value && (jumpName === 'JUMP_IF_FALSE' || jumpName === 'JUMP_IF_TRUE')) {
          const truthy = constTruthy(value);
          if (truthy !== null) {
            const jumpIns = ins[i + 1];
            const target = getTarget(jumpIns);
            const jumpTarget = jumpName === 'JUMP_IF_FALSE' ? !truthy : truthy;
            if (jumpTarget) {
              // Branch always taken: fold to an unconditional JUMP (old target coordinate).
              const replacement = { line: jumpIns.line || ins[i].line, op: opCode('JUMP'), operands: { target } };
              spliceInstructions(frame, i, 2, [replacement]);
            } else {
              // Branch never taken: condition has no side effects; remove both.
              spliceInstructions(frame, i, 2, []);
            }
            changed = true;
            break;
          }
        }
        if (value && (jumpName === 'LOGICAL_AND' || jumpName === 'LOGICAL_OR')) {
          const truthy = constTruthy(value);
          if (truthy !== null) {
            const jumpIns = ins[i + 1];
            const target = getTarget(jumpIns);
            const shortCircuits = jumpName === 'LOGICAL_AND' ? !truthy : truthy;
            if (!shortCircuits) {
              spliceInstructions(frame, i, 2, []);
            } else {
              const boolIns = {
                line: ins[i].line,
                op: opCode('BOOL_CONST'),
                operands: { val: jumpName === 'LOGICAL_OR' ? 1 : 0 },
              };
              const jumpRepl = { line: jumpIns.line || ins[i].line, op: opCode('JUMP'), operands: { target } };
              spliceInstructions(frame, i, 2, [boolIns, jumpRepl]);
            }
            changed = true;
            break;
          }
        }
      }
      void name;
    }
  }
}

export default function constFold(ir) {
  const out = cloneModule(ir);
  walkFrames(out.root, foldFrame);
  return out;
}
