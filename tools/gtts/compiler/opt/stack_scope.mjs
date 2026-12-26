// Redundant stack/scope traffic removal. Conservative peepholes only:
//  - NOP deletion
//  - pure constant push followed by POP deletion (both have no side effects;
//    the POP target is never removed if another jump could land on it)
//  - redundant POP_OLD after a pure push is not touched (POP sets result).
import {
  cloneModule, isConstPush, keepInstructions, opName, spliceInstructions, targetSet, walkFrames,
} from './helpers.mjs';

function cleanFrame(frame) {
  for (const ins of frame.instructions) {
    if (ins.child) cleanFrame(ins.child);
  }
  let changed = true;
  let guard = 0;
  while (changed && guard++ < 10000) {
    changed = false;
    const ins = frame.instructions;
    const targets = targetSet(frame);
    for (let i = 0; i < ins.length; i++) {
      if (opName(ins[i]) === 'NOP') {
        spliceInstructions(frame, i, 1, []);
        changed = true;
        break;
      }
      if (i + 1 < ins.length && isConstPush(ins[i]) && opName(ins[i + 1]) === 'POP' &&
          !targets.has(i + 1)) {
        spliceInstructions(frame, i, 2, []);
        changed = true;
        break;
      }
    }
  }
  // Drop any remaining NOPs (including targets that map to them).
  keepInstructions(frame, (ins) => opName(ins) !== 'NOP');
}

export default function stackScope(ir) {
  const out = cloneModule(ir);
  walkFrames(out.root, cleanFrame);
  return out;
}
