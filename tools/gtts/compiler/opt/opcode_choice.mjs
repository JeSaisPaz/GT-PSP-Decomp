// Cheapest direct opcode selection and safe helper inlining.
//  - Single-element constant array literal: ARRAY_CONST 1; elem; ARRAY_PUSH
//    becomes elem; ARRAY_CONST_OLD 1 (direct one-instruction array build).
//  - Legacy POP_OLD canonicalises to POP (identical semantics).
//  - Pure small module helpers called with constant arguments are inlined so
//    hot paths pay no call/frame setup. Only bodies made of constants, parameter
//    loads and pure unary/binary operators are eligible; anything with scope,
//    attribute, native, object or control-flow effects is left untouched.
import {
  cloneInstruction, cloneModule, constantInfo, frameHasChildOps, isConstPush, opCode, opName,
  spliceInstructions, targetSet, walkFrames,
} from './helpers.mjs';

function chooseFrame(frame) {
  for (const ins of frame.instructions) {
    if (ins.child) chooseFrame(ins.child);
  }
  let changed = true;
  let guard = 0;
  while (changed && guard++ < 10000) {
    changed = false;
    const ins = frame.instructions;
    const targets = targetSet(frame);
    for (let i = 0; i < ins.length; i++) {
      const name = opName(ins[i]);
      if (name === 'POP_OLD') {
        ins[i] = { ...cloneInstruction(ins[i]), op: opCode('POP'), operands: {} };
        changed = true;
        break;
      }
      if (name === 'ARRAY_CONST' && Number(ins[i].operands.count) === 1 &&
          i + 2 < ins.length && isConstPush(ins[i + 1]) && opName(ins[i + 2]) === 'ARRAY_PUSH' &&
          !targets.has(i + 1) && !targets.has(i + 2)) {
        const elem = cloneInstruction(ins[i + 1]);
        const build = { line: ins[i + 2].line || ins[i].line, op: opCode('ARRAY_CONST_OLD'), operands: { count: 1 } };
        spliceInstructions(frame, i, 3, [elem, build]);
        changed = true;
        break;
      }
    }
  }
}

const PURE_OPS = new Set([
  'NIL_CONST', 'BOOL_CONST', 'INT_CONST', 'UINT_CONST', 'LONG_CONST', 'ULONG_CONST',
  'FLOAT_CONST', 'DOUBLE_CONST', 'STRING_CONST', 'VARIABLE_EVAL',
  'UNARY_OPERATOR', 'BINARY_OPERATOR',
]);

function analyzePurity(child) {
  if (!child) return null;
  if (child.captured?.length || Number(child.static || 0) !== 0 || child.hasRest) return null;
  if (frameHasChildOps(child)) return null;
  const body = child.instructions || [];
  if (body.length < 2) return null;
  const params = (child.params || []).map((p) => ({ name: p.name, index: Number(p.index) }));
  const paramByIndex = new Map(params.map((p, pos) => [p.index, { ...p, pos }]));
  const last = body[body.length - 1];
  if (opName(last) !== 'SET_STATE' || Number(last.operands.mode) !== 1) return null;
  let height = 0;
  for (let i = 0; i < body.length - 1; i++) {
    const b = body[i];
    const bn = opName(b);
    if (!bn || !PURE_OPS.has(bn)) return null;
    if (isConstPush(b)) {
      height += 1;
    } else if (bn === 'VARIABLE_EVAL') {
      const syms = Array.isArray(b.operands.syms) ? b.operands.syms : [];
      const idx = Number(b.operands.idx);
      const param = paramByIndex.get(idx);
      if (!param || syms.length !== 1 || syms[0] !== param.name) return null;
      height += 1;
    } else if (bn === 'UNARY_OPERATOR') {
      if (height < 1) return null;
    } else if (bn === 'BINARY_OPERATOR') {
      if (height < 2) return null;
      height -= 1;
    }
  }
  if (height !== 1) return null;
  return { params, paramByIndex, body: body.slice(0, -1) };
}

function analyzeHelper(ins) {
  if (opName(ins) !== 'FUNCTION_DEFINE' || !ins.child) return null;
  const pure = analyzePurity(ins.child);
  if (!pure) return null;
  return { ...pure, name: ins.operands && ins.operands.name, module: true };
}

// The small functions this frame keeps in a variable. `moved`: the variable gets another value, too, so which function a
// call finds is not known here, and it stays a call.
function collectLocalHelpers(frame) {
  const map = new Map();
  const writes = new Map();
  const ins = frame.instructions || [];
  ins.forEach(({ operands }, i) => {
    if (opName(ins[i]) !== 'VARIABLE_PUSH' || operands.syms?.length !== 1) return;
    const key = `${operands.syms[0]}:${Number(operands.idx) >>> 0}`;
    const before = ins[i - 1];
    writes.set(key, [...writes.get(key) ?? [], { ins: ins[i], nothing: Boolean(before) && opName(before) === 'NIL_CONST' }]);
    if (i < 2 || !before.child || opName(before) !== 'FUNCTION_CONST' || opName(ins[i + 1] ?? {}) !== 'ASSIGN_POP') return;
    const pure = analyzePurity(before.child);
    if (pure) map.set(key, { ...pure, name: operands.syms[0], module: false, written: ins[i] });
  });
  for (const [key, helper] of map) {
    const values = writes.get(key).filter((write) => !write.nothing);
    helper.moved = writes.get(key).length > 1;
    helper.warned = values.length < 2;
    helper.last = values.at(-1).ins;
  }
  return map;
}

function inlineIntoFrame(frame, moduleHelpers, warn) {
  const localHelpers = collectLocalHelpers(frame);
  let changed = true;
  let guard = 0;
  while (changed && guard++ < 10000) {
    changed = false;
    const ins = frame.instructions;
    const targets = targetSet(frame);
    for (let i = 0; i < ins.length; i++) {
      const load = ins[i];
      if (opName(load) !== 'VARIABLE_EVAL') continue;
      const syms = Array.isArray(load.operands.syms) ? load.operands.syms : [];
      if (syms.length === 0) continue;
      let helper = null;
      if (syms.length === 1) {
        const local = localHelpers.get(`${syms[0]}:${Number(load.operands.idx) >>> 0}`);
        if (local) helper = local;
      }
      if (!helper) {
        const mod = moduleHelpers.get(syms[0]);
        if (mod && ((syms.length === 2 && syms[1] === mod.name && Number(load.operands.idx) === 0) ||
                    (syms.length === 1 && syms[0] === mod.name && Number(load.operands.idx) === 0))) {
          helper = mod;
        }
      }
      if (!helper) continue;
      const nargs = helper.params.length;
      const callIndex = i + 1 + nargs;
      if (callIndex >= ins.length) continue;
      const call = ins[callIndex];
      if (opName(call) !== 'CALL' || Number(call.operands.nargs) !== nargs) continue;
      let ok = true;
      for (let j = i + 1; j <= callIndex; j++) {
        if (targets.has(j)) { ok = false; break; }
      }
      if (!ok) continue;
      const args = [];
      for (let a = 0; a < nargs; a++) {
        const argIns = ins[i + 1 + a];
        if (!isConstPush(argIns) || !constantInfo(argIns)) { ok = false; break; }
        args.push(argIns);
      }
      if (!ok) continue;
      if (helper.moved) {
        // Older versions of the compiler put the last function here, which is right only straight behind it.
        const from = ins.indexOf(helper.last);
        const right = helper.last === helper.written && from < i && ![...targets].some((target) => target > from && target <= i);
        if (!right && !helper.warned) warn?.(load.line, helper.name);
        helper.warned ||= !right;
        continue;
      }
      const replacement = [];
      for (const b of helper.body) {
        if (opName(b) === 'VARIABLE_EVAL') {
          const param = helper.paramByIndex.get(Number(b.operands.idx));
          if (!param) { ok = false; break; }
          const arg = cloneInstruction(args[param.pos]);
          arg.line = b.line || arg.line;
          replacement.push(arg);
        } else {
          replacement.push(cloneInstruction(b));
        }
      }
      if (!ok) continue;
      spliceInstructions(frame, i, callIndex - i + 1, replacement);
      changed = true;
      break;
    }
  }
}

export function inlineHelpers(ir, warn) {
  const out = cloneModule(ir);
  const helpers = new Map();
  const helperFrames = new Set();
  for (const ins of out.root.instructions || []) {
    const info = analyzeHelper(ins);
    if (info && info.name && !helpers.has(info.name)) {
      helpers.set(info.name, info);
      helperFrames.add(ins.child);
    }
  }
  walkFrames(out.root, (frame) => {
    if (!helperFrames.has(frame)) inlineIntoFrame(frame, helpers, warn);
  });
  return out;
}

export default function opcodeChoice(ir) {
  const out = cloneModule(ir);
  walkFrames(out.root, chooseFrame);
  return out;
}
