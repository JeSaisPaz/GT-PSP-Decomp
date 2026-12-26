// Adhoc v12 ModuleIR constructors and helpers.

export const CHILD_FRAME_OPS = new Set([0x0a, 0x14, 0x28, 0x29]);

export function createModuleIR({ version = 12, versionText, symbols = [], root } = {}) {
  if (!root) throw new Error('root CodeFrame required');
  return {
    magic: 'ADCH',
    version,
    versionText: versionText ?? String(version).padStart(3, '0'),
    symbols: [...symbols],
    root,
  };
}

export function createFrame({
  hasDebug = true,
  version = 12,
  source = null,
  hasRest = false,
  params = [],
  captured = [],
  unknown = 0,
  stack = 0,
  local = 0,
  static: staticSize = 0,
  instructions = [],
} = {}) {
  return {
    hasDebug: Boolean(hasDebug),
    version,
    source,
    hasRest: Boolean(hasRest),
    params: params.map(([name, index]) => ({ name, index })),
    captured: captured.map(([name, index]) => ({ name, index })),
    unknown,
    stack,
    local,
    static: staticSize,
    instructions,
  };
}

export function createInstruction({ line = 0, op, operands = {}, child = null } = {}) {
  const instruction = { line, op, operands };
  if (child !== null && child !== undefined) instruction.child = child;
  return instruction;
}

export function childFrameOf(instruction) {
  return instruction?.child ?? null;
}

export function walkFrames(root, visitor, depth = 0, parent = null) {
  visitor(root, depth, parent);
  for (const ins of root.instructions) {
    if (ins.child) walkFrames(ins.child, visitor, depth + 1, { frame: root, instruction: ins });
  }
}

export function countTree(root) {
  let frames = 1;
  let instructions = root.instructions.length;
  for (const ins of root.instructions) {
    if (ins.child) {
      const child = countTree(ins.child);
      frames += child.frames;
      instructions += child.instructions;
    }
  }
  return { frames, instructions };
}

export function validateModuleIR(ir) {
  if (!ir || ir.magic !== 'ADCH') throw new Error('ModuleIR must be an ADCH module');
  if (!Number.isInteger(ir.version)) throw new Error('ModuleIR version must be an integer');
  if (!Array.isArray(ir.symbols) || !ir.symbols.every((s) => typeof s === 'string')) {
    throw new Error('ModuleIR symbols must be strings');
  }
  walkFrames(ir.root, (frame, depth) => {
    if (!frame || !Array.isArray(frame.instructions)) throw new Error(`bad frame at depth ${depth}`);
    for (const ins of frame.instructions) {
      if (!Number.isInteger(ins.op) || ins.op < 0 || ins.op > 0x42) {
        throw new Error(`bad opcode ${ins.op}`);
      }
      if (CHILD_FRAME_OPS.has(ins.op) && !ins.child) {
        throw new Error(`opcode 0x${ins.op.toString(16)} requires a child frame`);
      }
    }
  });
  return ir;
}
