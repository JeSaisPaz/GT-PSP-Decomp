#!/usr/bin/env node
// decompiler-CFG basic-block coverage for the 71 shipped scripts.
// Denominator: every basic block of every code frame in the ADCH012 module
// (root and nested child frames), computed from the parsed ModuleIR.
import { readFileSync, readdirSync, statSync, writeFileSync as writeFileSyncFn } from 'node:fs';
import { createHash } from 'node:crypto';
import { join, relative, resolve, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseModule } from '../../adhoc/lib/adc.mjs';
import { OPCODES } from '../../adhoc/lib/opcodes.mjs';

const here = dirname(fileURLToPath(import.meta.url));
export const repoRoot = resolve(here, '..', '..', '..');
const OPNAME = OPCODES.map((e) => e.name);

// Terminators: opcode -> { fall, target }. Targets are absolute frame instruction indices.
export const FLOW = Object.freeze({
  13: { fall: false, target: true },  // JUMP
  14: { fall: true, target: true },   // JUMP_IF_TRUE
  15: { fall: true, target: true },   // JUMP_IF_FALSE
  18: { fall: true, target: true },   // LOGICAL_AND_OLD
  19: { fall: true, target: true },   // LOGICAL_OR_OLD
  31: { fall: false, target: false }, // THROW
  32: { fall: true, target: true },   // TRY_CATCH (catch edge)
  49: { fall: false, target: false }, // LEAVE
  63: { fall: true, target: true },   // LOGICAL_AND
  64: { fall: true, target: true },   // LOGICAL_OR
});

export function frameKeyOf(path) {
  return path.length ? path.join('/') : 'root';
}

export function analyzeFrame(frame, framePath = [], out = [], label = 'root') {
  const key = frameKeyOf(framePath);
  const n = frame.instructions.length;
  const targets = new Set();
  const leaders = new Set();
  if (n > 0) leaders.add(0);
  for (let i = 0; i < n; i++) {
    const ins = frame.instructions[i];
    const flow = FLOW[ins.op];
    if (flow && flow.target) {
      const t = ins.operands && ins.operands.target;
      if (!Number.isInteger(t) || t < 0 || t > n) {
        throw new Error(`bad jump target at ${key}[${i}] op=${OPNAME[ins.op]}: ${t}`);
      }
      targets.add(t);
      if (t < n) leaders.add(t);
    }
    if (flow) {
      if (flow.fall && i + 1 < n) leaders.add(i + 1);
      if (!flow.fall && i + 1 < n) leaders.add(i + 1);
    }
  }
  const starts = [...leaders].sort((a, b) => a - b);
  const blocks = [];
  const startToBlock = new Map();
  for (let b = 0; b < starts.length; b++) {
    const start = starts[b];
    const end = (b + 1 < starts.length ? starts[b + 1] : n) - 1;
    if (end < start) continue;
    const block = {
      id: `${key}@${start}`,
      frame: key,
      frameIndex: out.frames.length,
      start,
      end,
      ops: frame.instructions.slice(start, end + 1).map((ins) => OPNAME[ins.op]),
      terminator: OPNAME[frame.instructions[end].op],
    };
    blocks.push(block);
    startToBlock.set(start, block.id);
  }
  const frameInfo = {
    frame: key,
    frameIndex: out.frames.length,
    label,
    source: frame.source ?? null,
    instructions: n,
    blocks: blocks.length,
    blockIds: blocks.map((b) => b.id),
  };
  out.frames.push(frameInfo);
  out.blocks.push(...blocks);
  // Edges: fallthrough after a non-fall terminator is unreachable; keep explicit CFG edges.
  for (const block of blocks) {
    const edge = frame.instructions[block.end];
    const flow = FLOW[edge.op];
    const succ = [];
    if (!flow || flow.fall) {
      const nextStart = block.end + 1;
      if (nextStart < n && startToBlock.has(nextStart)) succ.push(startToBlock.get(nextStart));
    }
    if (flow && flow.target) {
      const t = edge.operands.target;
      if (t < n && startToBlock.has(t)) succ.push(startToBlock.get(t));
    }
    block.succ = succ;
  }
  for (let i = 0; i < n; i++) {
    const child = frame.instructions[i].child;
    if (child) {
      const op = OPNAME[frame.instructions[i].op];
      const nm = frame.instructions[i].operands?.name;
      const childLabel = typeof nm === 'string' && nm ? `${op}:${nm}` : `${op}:${i}`;
      analyzeFrame(child, [...framePath, `${i}:${op}`], out, childLabel);
    }
  }
  return out;
}

export function analyzeIR(ir, scriptPath = '') {
  const out = { frames: [], blocks: [] };
  analyzeFrame(ir.root, [], out);
  const byId = new Map(out.blocks.map((b) => [b.id, b]));
  return {
    path: scriptPath,
    frames: out.frames,
    blocks: out.blocks,
    blockIds: out.blocks.map((b) => b.id),
    byId,
    instructionCount: out.frames.reduce((a, f) => a + f.instructions, 0),
    symbolCount: ir.symbols.length,
  };
}

export function analyzeScript(file, { baseDir = join(repoRoot, 'extracted', 'vol') } = {}) {
  const bytes = readFileSync(file);
  const ir = parseModule(new Uint8Array(bytes));
  const path = relative(baseDir, file).replaceAll('\\', '/');
  const result = analyzeIR(ir, path);
  result.sha256 = createHash('sha256').update(bytes).digest('hex');
  result.bytes = bytes.length;
  return result;
}

export function findScripts(baseDir = join(repoRoot, 'extracted', 'vol')) {
  const out = [];
  const walk = (dir) => {
    for (const name of readdirSync(dir).sort()) {
      const full = join(dir, name);
      const st = statSync(full);
      if (st.isDirectory()) walk(full);
      else if (name.endsWith('.adc')) out.push(full);
    }
  };
  walk(baseDir);
  return out.sort();
}

export function loadGapRegistry(file = join(here, 'coverage_gaps.json')) {
  const data = JSON.parse(readFileSync(file, 'utf8'));
  if (data.schemaVersion !== 1) throw new Error(`unsupported coverage_gaps schemaVersion ${data.schemaVersion}`);
  if (!data.scripts || typeof data.scripts !== 'object') throw new Error('coverage_gaps.scripts must be an object');
  return data;
}

// Gap entry covers a whole block: frame + start + end must match a real block.
export function validateGapRegistry(registry, scripts) {
  const errors = [];
  const byPath = new Map(scripts.map((s) => [s.path, s]));
  for (const [scriptPath, entry] of Object.entries(registry.scripts)) {
    const script = byPath.get(scriptPath);
    if (!script) {
      errors.push(`unknown script in coverage_gaps: ${scriptPath}`);
      continue;
    }
    if (!entry || !Array.isArray(entry.gaps)) {
      errors.push(`${scriptPath}: entry.gaps must be an array`);
      continue;
    }
    for (const gap of entry.gaps) {
      const block = script.blocks.find(
        (b) => b.frame === gap.frame && b.start === gap.start && b.end === gap.end,
      );
      if (!block) {
        errors.push(`${scriptPath}: gap ${gap.frame}@${gap.start}-${gap.end} is not a block`);
        continue;
      }
      if (typeof gap.reason !== 'string' || gap.reason.trim() === '') {
        errors.push(`${scriptPath}: gap ${gap.frame}@${gap.start} has no reason`);
      }
    }
  }
  return errors;
}

export function coverageFromHits(script, hits) {
  const covered = new Set();
  for (const hit of hits || []) {
    if (typeof hit === 'string') {
      if (script.byId.has(hit)) covered.add(hit);
      continue;
    }
    const frame = hit.frame ?? hit.frameKey;
    const pc = hit.pc ?? hit.instruction ?? hit.start;
    if (typeof frame !== 'string' || !Number.isInteger(pc)) continue;
    const block = script.blocks.find((b) => b.frame === frame && pc >= b.start && pc <= b.end);
    if (block) covered.add(block.id);
  }
  return covered;
}

export function scriptCoverageReport(script, { hits = null, gapRegistry = null, rules = { minPercent: 90, smallScriptBlocks: 4, smallScriptPercent: 100 } } = {}) {
  const total = script.blocks.length;
  const covered = hits ? coverageFromHits(script, hits) : new Set();
  const gaps = gapRegistry?.scripts?.[script.path]?.gaps || [];
  const reasoned = new Set();
  const unreasoned = [];
  for (const block of script.blocks) {
    if (covered.has(block.id)) continue;
    const match = gaps.find((g) => g.frame === block.frame && g.start === block.start && g.end === block.end);
    if (match && typeof match.reason === 'string' && match.reason.trim() !== '') reasoned.add(block.id);
    else unreasoned.push(block.id);
  }
  const percent = total === 0 ? 100 : (covered.size / total) * 100;
  const requiredPercent = total <= rules.smallScriptBlocks ? rules.smallScriptPercent : rules.minPercent;
  return {
    path: script.path,
    sha256: script.sha256,
    bytes: script.bytes,
    symbols: script.symbolCount,
    frames: script.frames.length,
    instructions: script.instructionCount,
    blocks: total,
    blocksByFrame: script.frames.map((f) => ({ frame: f.frame, blocks: f.blocks, instructions: f.instructions })),
    blocksCovered: covered.size,
    coveragePercent: Number(percent.toFixed(2)),
    requiredPercent,
    meetsBar: percent >= requiredPercent,
    reasonedGaps: reasoned.size,
    unreasonedGaps: unreasoned.length,
    unreasonedBlockIds: unreasoned,
  };
}

export function gapReason(script, frameInfo, block, frameHasCovered) {
  const label = frameInfo?.label || block.frame;
  if (block.frame === 'root') {
    return `module init / top-level frame (${script.path}) not executed by direct entry-function fixtures; requires a game-route module-load trace`;
  }
  if (!frameHasCovered) {
    if (label.startsWith('METHOD_DEFINE')) {
      return `method frame ${label} (${block.frame}@${block.start}-${block.end}) not invoked by direct top-level FUNCTION_DEFINE fixtures; requires a method/context fixture or game-route trace`;
    }
    if (label.startsWith('FUNCTION_DEFINE') && block.frame.split('/').length === 1) {
      return `direct function entry ${label} (${block.frame}@${block.start}-${block.end}, terminator ${block.terminator}) aborted before any block: nil/default fixture arguments do not supply the required object/module context; requires fixture args or a game-route trace`;
    }
    return `nested closure frame ${label} (${block.frame}@${block.start}-${block.end}) not reached by direct top-level fixtures; requires a calling fixture or game-route trace`;
  }
  return `unreached branch in ${label} (${block.frame}@${block.start}-${block.end}; terminator ${block.terminator}); nil direct-fixture arguments do not take this path; requires a context fixture or game-route trace`;
}

export function fillGapRegistry({ baseDir = join(repoRoot, 'extracted', 'vol'), gapsFile = join(here, 'coverage_gaps.json'), hitsByScript = null } = {}) {
  const registry = loadGapRegistry(gapsFile);
  const scripts = findScripts(baseDir).map((f) => analyzeScript(f, { baseDir }));
  const schemaErrors = validateGapRegistry(registry, scripts);
  if (schemaErrors.length) throw new Error('existing coverage_gaps has schema errors: ' + schemaErrors[0]);
  let added = 0;
  let total = 0;
  for (const script of scripts) {
    const covered = coverageFromHits(script, hitsByScript?.[script.path] || []);
    const coveredFrames = new Set();
    for (const id of covered) {
      const b = script.byId.get(id);
      if (b) coveredFrames.add(b.frame);
    }
    const entry = registry.scripts[script.path] || (registry.scripts[script.path] = { gaps: [] });
    if (!Array.isArray(entry.gaps)) entry.gaps = [];
    const have = new Set(entry.gaps.map((g) => `${g.frame}\u0000${g.start}\u0000${g.end}`));
    for (const block of script.blocks) {
      if (covered.has(block.id)) continue;
      const key = `${block.frame}\u0000${block.start}\u0000${block.end}`;
      if (have.has(key)) continue;
      const frameInfo = script.frames.find((f) => f.frame === block.frame);
      entry.gaps.push({
        frame: block.frame,
        start: block.start,
        end: block.end,
        reason: gapReason(script, frameInfo, block, coveredFrames.has(block.frame)),
      });
      have.add(key);
      added++;
    }
    entry.gaps.sort((a, b) => {
      const fi = (f) => script.frames.find((x) => x.frame === f)?.frameIndex ?? 0;
      return fi(a.frame) - fi(b.frame) || a.start - b.start;
    });
    total += entry.gaps.length;
  }
  writeGaps(gapsFile, registry);
  return { added, total, scripts: scripts.length };
}

function writeGaps(file, registry) {
  writeFileSyncFn(file, JSON.stringify(registry, null, 2) + '\n');
}

export function reportScripts({ baseDir = join(repoRoot, 'extracted', 'vol'), gapsFile = join(here, 'coverage_gaps.json'), hitsByScript = null, gate = false } = {}) {
  const files = findScripts(baseDir);
  const scripts = files.map((f) => analyzeScript(f, { baseDir }));
  const registry = loadGapRegistry(gapsFile);
  const schemaErrors = validateGapRegistry(registry, scripts);
  const perScript = scripts.map((s) =>
    scriptCoverageReport(s, { hits: hitsByScript?.[s.path] || null, gapRegistry: registry, rules: registry.rules }),
  );
  const sum = (key) => perScript.reduce((a, s) => a + s[key], 0);
  const summary = {
    scripts: perScript.length,
    frames: sum('frames'),
    instructions: sum('instructions'),
    blocks: sum('blocks'),
    blocksCovered: sum('blocksCovered'),
    reasonedGaps: sum('reasonedGaps'),
    unreasonedGaps: sum('unreasonedGaps'),
    scriptsMeetingBar: perScript.filter((s) => s.meetsBar).length,
    schemaErrors: schemaErrors.length,
    gatePassed: false,
  };
  summary.gatePassed = schemaErrors.length === 0 && perScript.every((s) => s.meetsBar) && summary.unreasonedGaps === 0;
  return { schemaVersion: 1, summary, schemaErrors, scripts: perScript };
}

function main(argv) {
  let baseDir = join(repoRoot, 'extracted', 'vol');
  let gapsFile = join(here, 'coverage_gaps.json');
  let hitsFile = null;
  let json = false;
  let gate = false;
  let showUncovered = false;
  let fillGaps = false;
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--json') json = true;
    else if (a === '--gate') gate = true;
    else if (a === '--uncovered') showUncovered = true;
    else if (a === '--fill-gaps') fillGaps = true;
    else if (a === '--base-dir') baseDir = resolve(argv[++i]);
    else if (a === '--gaps') gapsFile = resolve(argv[++i]);
    else if (a === '--hits') hitsFile = resolve(argv[++i]);
    else if (a === '-h' || a === '--help') {
      console.log('usage: node tools/gtts/diff/coverage.mjs [--json] [--gate] [--hits <hits.json>] [--gaps <file>] [--uncovered] [--fill-gaps]');
      return 0;
    } else throw new Error(`unexpected argument: ${a}`);
  }
  const hitsByScript = hitsFile ? JSON.parse(readFileSync(hitsFile, 'utf8')) : null;
  if (fillGaps) {
    const filled = fillGapRegistry({ baseDir, gapsFile, hitsByScript });
    console.error(`coverage-gaps: added=${filled.added} total=${filled.total} scripts=${filled.scripts}`);
  }
  const report = reportScripts({ baseDir, gapsFile, hitsByScript, gate });
  if (json) {
    process.stdout.write(JSON.stringify(report, null, 2) + '\n');
  } else {
    for (const s of report.scripts) {
      console.log(`${s.path}\tblocks=${s.blocks}\tframes=${s.frames}\tinsns=${s.instructions}\tcovered=${s.blocksCovered}\tcoverage=${s.coveragePercent}%\tmeetsBar=${s.meetsBar}`);
    }
    console.log(`summary scripts=${report.summary.scripts} frames=${report.summary.frames} instructions=${report.summary.instructions} blocks=${report.summary.blocks} covered=${report.summary.blocksCovered} unreasonedGaps=${report.summary.unreasonedGaps} schemaErrors=${report.summary.schemaErrors}`);
    if (showUncovered) {
      for (const s of report.scripts) {
        if (s.unreasonedBlockIds.length) console.log(`${s.path}: unreasoned ${s.unreasonedBlockIds.join(',')}`);
      }
    }
    for (const e of report.schemaErrors) console.error('gap-schema: ' + e);
  }
  return gate && !report.summary.gatePassed ? 1 : 0;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try {
    process.exitCode = main(process.argv.slice(2));
  } catch (err) {
    console.error(err.stack || String(err));
    process.exitCode = 2;
  }
}
