// What the game's script machine does not check itself, checked on every build of a mod: that no path of a function
// runs past its end, that its value stack is as deep at a place however that is reached, and that each slot it names
// is its own. Also counts how many values the function has on that stack at most, which the machine takes from the file.
import { OPCODES } from '../../adhoc/lib/opcodes.mjs';

const NAMES = new Map(OPCODES.map((entry) => [entry.op, entry.name]));

// By how many values an instruction makes the stack higher.
const MOVES = {
  NIL_CONST: 1, INT_CONST: 1, UINT_CONST: 1, LONG_CONST: 1, ULONG_CONST: 1, FLOAT_CONST: 1, DOUBLE_CONST: 1,
  BOOL_CONST: 1, STRING_CONST: 1, SYMBOL_CONST: 1, VOID_CONST: 1, ARRAY_CONST: 1, MAP_CONST: 1,
  VARIABLE_PUSH: 1, VARIABLE_EVAL: 1,
  NOP: 0, ATTRIBUTE_PUSH: 0, ATTRIBUTE_EVAL: 0, UNARY_OPERATOR: 0, UNARY_ASSIGN_OPERATOR: 0, EVAL: 0, SOURCE_FILE: 0,
  MODULE_DEFINE: 0, CLASS_DEFINE: 0, STATIC_DEFINE: 0, LEAVE: 0, JUMP: 0,
  POP: -1, ARRAY_PUSH: -1, ELEMENT_PUSH: -1, ELEMENT_EVAL: -1, BINARY_OPERATOR: -1, BINARY_ASSIGN_OPERATOR: -1,
  ASSIGN: -1, ATTRIBUTE_DEFINE: -1, JUMP_IF_FALSE: -1, JUMP_IF_TRUE: -1, LOGICAL_AND: -1, LOGICAL_OR: -1,
  ASSIGN_POP: -2, MAP_INSERT: -2,
};

function moveOf(name, { operands, child }) {
  const taken = child ? child.params.length + child.captured.length : 0;
  switch (name) {
    case 'CALL': return -operands.nargs;
    case 'LIST_ASSIGN': return -operands.count;
    case 'ARRAY_CONST_OLD': return 1 - operands.count;
    case 'SET_STATE': return operands.mode === 0 ? 0 : -1;
    case 'FUNCTION_DEFINE': case 'METHOD_DEFINE': return -taken;
    case 'FUNCTION_CONST': return 1 - taken;
    default: return MOVES[name];
  }
}

// What is wrong with a function, as [message, line], or null.
function check(frame) {
  const { instructions } = frame;
  const at = new Array(instructions.length).fill(-1);  // values on the stack before each instruction
  const paths = [[0, 0]];
  let deepest = 0;
  for (const { index } of frame.params) if (index >= frame.local) return ['a parameter without a slot', 0];
  while (paths.length) {
    let [i, depth] = paths.pop();
    for (;;) {
      const ins = instructions[i];
      const line = (ins ?? instructions.at(-1))?.line ?? 0;
      if (!ins) return ['code that runs past its end', line];
      if (at[i] >= 0) {
        if (at[i] !== depth) return [`${at[i]} and ${depth} values where two ways meet`, line];
        break;
      }
      at[i] = depth;
      const name = NAMES.get(ins.op);
      const { syms, idx, target, mode } = ins.operands;
      if (idx !== undefined) {
        const own = syms.length > 1 ? idx < frame.static : idx >= 0x80000000 ? 0xffffffff - idx < frame.captured.length : idx < frame.local;
        if (!own) return [`a slot that is not there (${syms.at(-1)})`, line];
      }
      const move = moveOf(name, ins);
      if (move === undefined) return [`the instruction ${name}`, line];
      // `&&` and `||` leave the value that stops them.
      if (target !== undefined) paths.push([target, name.startsWith('LOGICAL') ? depth : depth + move]);
      depth += move;
      if (depth < 0) return ['a value taken from an empty stack', line];
      deepest = Math.max(deepest, depth);
      if (name === 'JUMP' || (name === 'SET_STATE' && mode === 1)) break;
      ++i;
      if (i === instructions.length && name === 'SET_STATE') break;  // the end of the module
    }
  }
  frame.stack = Math.max(16, deepest);
  for (const { child } of instructions) {
    const wrong = child && check(child);
    if (wrong) return wrong;
  }
  return null;
}

/** Sets the size of the value stack in every function of `ir`; answers what the machine could not run, or null. */
export function verify(ir) {
  return check(ir.root);
}
