// Dead-code removal: compute reachability in each frame from entry 0 and drop
// instructions that can never execute. Jumps/conditionals/try handlers keep
// their blocks; SET_STATE 1 (return) and THROW have no fallthrough; SET_STATE 0/2
// keep fallthrough because they unwind scopes or resume after yield.
import { cloneModule, getTarget, hasTarget, keepInstructions, opName, walkFrames } from './helpers.mjs';

function reachable(ins) {
  const n = ins.length;
  const mark = new Uint8Array(n);
  const queue = [];
  const push = (i) => {
    if (i >= 0 && i < n && !mark[i]) {
      mark[i] = 1;
      queue.push(i);
    }
  };
  push(0);
  for (let q = 0; q < queue.length; q++) {
    const i = queue[q];
    const insI = ins[i];
    const name = opName(insI);
    if (hasTarget(insI)) push(getTarget(insI));
    if (name === 'JUMP' || name === 'THROW') {
      // JUMP transfers to its target only; THROW reaches only a catch target
      // (already marked from a reachable TRY_CATCH) or aborts the thread.
      continue;
    }
    if (name === 'SET_STATE' || name === 'SET_STATE_OLD') {
      const mode = Number(insI.operands.mode ?? 0);
      if (mode === 1) continue; // return leaves this frame; no fallthrough
      if (name === 'SET_STATE_OLD' && mode === 0) continue;
    }
    push(i + 1);
  }
  return mark;
}

function cleanFrame(frame) {
  for (const ins of frame.instructions) {
    if (ins.child) cleanFrame(ins.child);
  }
  const ins = frame.instructions;
  if (ins.length === 0) return;
  const mark = reachable(ins);
  if (mark.every((v) => v === 1)) return;
  keepInstructions(frame, (_ins, i) => mark[i] === 1);
}

export default function deadCode(ir) {
  const out = cloneModule(ir);
  walkFrames(out.root, cleanFrame);
  return out;
}
