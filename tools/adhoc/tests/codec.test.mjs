import { readFileSync, readdirSync, statSync } from 'node:fs';
import { join, relative } from 'node:path';
import { parseModule, emitModule } from '../lib/adc.mjs';
import { countTree } from '../lib/ir.mjs';

const ROOT = join(import.meta.dirname, '..', '..', '..');
const VOL = join(ROOT, 'extracted', 'vol');
const AUDIT = join(ROOT, 'work', 'adhoc', 'adc_audit.tsv');

function findAdc(dir, out = []) {
  for (const name of readdirSync(dir)) {
    const full = join(dir, name);
    const st = statSync(full);
    if (st.isDirectory()) findAdc(full, out);
    else if (name.endsWith('.adc')) out.push(full);
  }
  return out;
}

const auditRows = new Map();
const lines = readFileSync(AUDIT, 'utf8').trim().split('\n');
for (const line of lines.slice(1)) {
  const [file, bytes, symbols, frames, instructions, gaps, overlaps, status] = line.split('\t');
  auditRows.set(file, { bytes: +bytes, symbols: +symbols, frames: +frames, instructions: +instructions, gaps: +gaps, overlaps: +overlaps, status });
}

const files = findAdc(VOL).sort();
let failures = 0;
let totalBytes = 0;
let totalFrames = 0;
let totalInstructions = 0;
let totalSymbols = 0;
const seenAudit = new Set();

for (const path of files) {
  const rel = relative(ROOT, path);
  try {
    const data = new Uint8Array(readFileSync(path));
    const ir = parseModule(data);
    const out = emitModule(ir);
    if (out.length !== data.length) throw new Error(`length ${out.length} != ${data.length}`);
    for (let i = 0; i < data.length; i++) {
      if (out[i] !== data[i]) throw new Error(`byte mismatch at 0x${i.toString(16)}`);
    }
    if (ir.coverage.gaps !== 0 || ir.coverage.overlaps !== 0) {
      throw new Error(`coverage gaps=${ir.coverage.gaps} overlaps=${ir.coverage.overlaps}`);
    }
    const stats = countTree(ir.root);
    const audit = auditRows.get(rel);
    if (!audit || audit.status !== 'OK') throw new Error('missing/failed audit row');
    if (audit.bytes !== data.length) throw new Error('audit bytes mismatch');
    if (audit.symbols !== ir.symbols.length) throw new Error('audit symbols mismatch');
    if (audit.frames !== stats.frames) throw new Error(`audit frames ${audit.frames} != ${stats.frames}`);
    if (audit.instructions !== stats.instructions) throw new Error(`audit insns ${audit.instructions} != ${stats.instructions}`);
    if (audit.gaps !== 0 || audit.overlaps !== 0) throw new Error('audit gaps/overlaps non-zero');
    seenAudit.add(rel);
    totalBytes += data.length;
    totalFrames += stats.frames;
    totalInstructions += stats.instructions;
    totalSymbols += ir.symbols.length;
  } catch (err) {
    failures++;
    console.error(`FAIL ${rel}: ${err.message}`);
  }
}

for (const rel of auditRows.keys()) {
  if (!seenAudit.has(rel)) {
    failures++;
    console.error(`FAIL audit row not parsed: ${rel}`);
  }
}

console.log(`files=${files.length} ok=${files.length - failures} fail=${failures}`);
console.log(`totals: bytes=${totalBytes} syms=${totalSymbols} frames=${totalFrames} insns=${totalInstructions}`);
if (files.length !== 71) {
  console.error(`expected 71 files, found ${files.length}`);
  process.exitCode = 1;
}
if (failures) process.exitCode = 1;
