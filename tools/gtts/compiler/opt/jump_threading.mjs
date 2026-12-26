// Jump threading and removal of jumps to the immediately following instruction.
// Target operands use absolute instruction indexes within each frame.
import {
  cloneModule, deleteInstruction, getTarget, hasTarget, opCode, opName, setTarget,
  targetSet, walkFrames,
} from './helpers.mjs';

function threadFrame(frame) {
  for (const ins of frame.instructions) {
    if (ins.child) threadFrame(ins.child);
  }
  let changed = true;
  let guard = 0;
  while (changed && guard++ < 10000) {
    changed = false;
    const ins = frame.instructions;
    // Resolve chains of unconditional JUMPs for every target-bearing opcode.
    for (const inst of ins) {
      if (!hasTarget(inst)) continue;
      let target = getTarget(inst);
      const seen = new Set();
      while (target < ins.length && opName(ins[target]) === 'JUMP' && !seen.has(target)) {
        seen.add(target);
        const next = getTarget(ins[target]);
        if (next === target) break;
        target = next;
      }
      if (target !== getTarget(inst)) {
        setTarget(inst, target);
        changed = true;
      }
    }
    // Remove JUMPs whose target is the next instruction.
    const targets = targetSet(frame);
    for (let i = 0; i < frame.instructions.length; i++) {
      const inst = frame.instructions[i];
      if (opName(inst) !== 'JUMP') continue;
      if (getTarget(inst) === i + 1) {
        // Deleting a jump maps any incoming target to the next kept instruction,
        // which is exactly the jump's target.
        deleteInstruction(frame, i);
        changed = true;
        break;
      }
      void targets;
      void opCode;
    }
  }
}

export default function jumpThreading(ir) {
  const out = cloneModule(ir);
  walkFrames(out.root, threadFrame);
  return out;
}
