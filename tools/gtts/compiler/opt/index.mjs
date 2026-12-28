// G6 mod-mode optimiser pipeline. Exact mode never calls this module.
import constFold from './const_fold.mjs';
import deadCode from './dead_code.mjs';
import jumpThreading from './jump_threading.mjs';
import stackScope from './stack_scope.mjs';
import opcodeChoice, { inlineHelpers } from './opcode_choice.mjs';
import { ensureSymbols } from './helpers.mjs';

// Fixed, tested pass order. Editing happens only on mod-mode IR; every pass is
// deterministic and preserves absolute jump indices and line metadata.
export const PASSES = Object.freeze([
  { name: 'inline_helpers', run: inlineHelpers },
  { name: 'const_fold', run: constFold },
  { name: 'dead_code', run: deadCode },
  { name: 'jump_threading', run: jumpThreading },
  { name: 'stack_scope', run: stackScope },
  { name: 'opcode_choice', run: opcodeChoice },
]);

export const PASS_NAMES = PASSES.map((p) => p.name);

// `options.warn(line, name)` hears of a variable whose calls older versions gave the wrong function.
export function optimize(ir, options = {}) {
  const requested = options.passes
    ? (Array.isArray(options.passes) ? options.passes : String(options.passes).split(',').map((s) => s.trim()).filter(Boolean))
    : PASS_NAMES;
  if (requested === 'off' || options.passes === 'off') return ir;
  const selected = new Set(requested);
  for (const name of selected) {
    if (!PASS_NAMES.includes(name)) throw new Error(`unknown optimiser pass: ${name}`);
  }
  let out = ir;
  for (const pass of PASSES) {
    if (selected.has(pass.name)) out = pass.run(out, options.warn);
  }
  return ensureSymbols(out);
}

export { constFold, deadCode, jumpThreading, stackScope, opcodeChoice, inlineHelpers };
