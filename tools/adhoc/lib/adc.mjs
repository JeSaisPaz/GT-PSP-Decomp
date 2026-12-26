// ADCH012 container parser/emitter and ModuleIR codec.
import { Buffer } from 'node:buffer';
import { OPCODE_BY_VALUE } from './opcodes.mjs';
import { encodeVarint, decodeVarint } from './varint.mjs';
import { CHILD_FRAME_OPS } from './ir.mjs';

export class AdcError extends Error {}

function decodeText(bytes, version) {
  if (version >= 9) {
    try {
      return new TextDecoder('utf-8', { fatal: true }).decode(bytes);
    } catch {
      return Buffer.from(bytes).toString('latin1');
    }
  }
  return Buffer.from(bytes).toString('latin1');
}

class ByteReader {
  constructor(data) {
    if (!(data instanceof Uint8Array)) data = new Uint8Array(data);
    this.data = data;
    this.pos = 0;
    this.spans = [];
    this.version = 12;
    this.symbols = [];
  }
  take(n) {
    const start = this.pos;
    const end = start + n;
    if (n < 0 || end > this.data.length) {
      throw new AdcError(`short read at ${start} (need ${n} bytes)`);
    }
    this.pos = end;
    this.spans.push([start, end]);
    return this.data.subarray(start, end);
  }
  u8() { return this.take(1)[0]; }
  u16() {
    const b = this.take(2);
    return b[0] | (b[1] << 8);
  }
  u32() {
    const b = this.take(4);
    return (b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24)) >>> 0;
  }
  u64() {
    const b = this.take(8);
    let value = 0n;
    for (let i = 7; i >= 0; i--) value = (value << 8n) | BigInt(b[i]);
    return value;
  }
  raw(n) { return this.take(n); }
  varint() { return decodeVarint(this); }
  symbol() {
    if (this.version >= 9) {
      const idx = this.varint();
      if (idx >= this.symbols.length) {
        throw new AdcError(`symbol index ${idx} out of range`);
      }
      return this.symbols[idx];
    }
    const len = this.u16();
    return decodeText(this.raw(len), 8);
  }
  symlist() {
    const n = this.u32();
    const out = [];
    for (let i = 0; i < n; i++) out.push(this.symbol());
    return out;
  }
}

class ByteWriter {
  constructor() {
    this.parts = [];
    this.length = 0;
  }
  writeBytes(bytes) {
    if (!(bytes instanceof Uint8Array)) bytes = new Uint8Array(bytes);
    this.parts.push(bytes);
    this.length += bytes.length;
  }
  u8(v) {
    if (!Number.isInteger(v) || v < 0 || v > 255) {
      throw new AdcError(`u8 out of range: ${v}`);
    }
    this.writeBytes(Uint8Array.of(v));
  }
  u16(v) {
    if (!Number.isInteger(v) || v < 0 || v > 65535) {
      throw new AdcError(`u16 out of range: ${v}`);
    }
    this.writeBytes(Uint8Array.of(v & 255, (v >>> 8) & 255));
  }
  u32(v) {
    const n = Number(v);
    if (!Number.isInteger(n) || n < 0 || n > 0xffffffff) {
      throw new AdcError(`u32 out of range: ${v}`);
    }
    this.writeBytes(Uint8Array.of(
      n & 255,
      (n >>> 8) & 255,
      (n >>> 16) & 255,
      (n >>> 24) & 255,
    ));
  }
  u64(v) {
    const n = typeof v === 'bigint' ? v : BigInt(v);
    if (n < 0n || n > 0xffffffffffffffffn) {
      throw new AdcError(`u64 out of range: ${v}`);
    }
    const bytes = new Uint8Array(8);
    let x = n;
    for (let i = 0; i < 8; i++) {
      bytes[i] = Number(x & 255n);
      x >>= 8n;
    }
    this.writeBytes(bytes);
  }
  varint(v) { this.writeBytes(encodeVarint(v)); }
  finish() {
    const out = new Uint8Array(this.length);
    let pos = 0;
    for (const part of this.parts) {
      out.set(part, pos);
      pos += part.length;
    }
    return out;
  }
}

function readOperands(r, op) {
  const v = r.version;
  switch (op) {
    case 0x00: return { operands: { count: r.u32() } };
    case 0x01: return { operands: {} };
    case 0x02: return { operands: { sym: r.symbol() } };
    case 0x03:
      if (v < 6) return { operands: { syms: [r.symbol()] } };
      return { operands: { syms: r.symlist() } };
    case 0x04: return { operands: { op: r.symbol() } };
    case 0x05: return { operands: { op: r.symbol() } };
    case 0x06: return { operands: { nargs: r.u32() } };
    case 0x07: return { operands: { name: r.symbol(), bases: r.symlist() } };
    case 0x08: return { operands: {} };
    case 0x09: return { operands: { bits: r.u32() } };
    case 0x0a:
    case 0x14: {
      const name = r.symbol();
      const child = parseFrame(r, r.version, 1);
      return { operands: { name }, child };
    }
    case 0x0b: {
      const mods = r.symlist();
      const name = r.symbol();
      const extra = v > 9 ? r.symbol() : null;
      return { operands: { mods, name, extra } };
    }
    case 0x0c: return { operands: { val: r.u32() } };
    case 0x0d: return { operands: { target: r.u32() } };
    case 0x0e: return { operands: { target: r.u32() } };
    case 0x0f: return { operands: { target: r.u32() } };
    case 0x10: return { operands: { count: r.u32() } };
    case 0x11: return { operands: { sym: r.symbol() } };
    case 0x12: return { operands: { target: r.u32() } };
    case 0x13: return { operands: { target: r.u32() } };
    case 0x15: return { operands: { syms: r.symlist() } };
    case 0x16: return { operands: {} };
    case 0x17: return { operands: {} };
    case 0x18: return { operands: {} };
    case 0x19: return { operands: { n: r.u32() } };
    case 0x1a: return { operands: {} };
    case 0x1b: return { operands: { mode: r.u8() } };
    case 0x1c: return { operands: { sym: r.symbol() } };
    case 0x1d: return { operands: { str: r.symbol() } };
    case 0x1e: return { operands: { n: r.u32() } };
    case 0x1f: return { operands: {} };
    case 0x20: return { operands: { target: r.u32() } };
    case 0x21: return { operands: { op: r.symbol() } };
    case 0x22: return { operands: { op: r.symbol() } };
    case 0x23: return { operands: { syms: r.symlist() } };
    case 0x24: return { operands: { syms: r.symlist(), idx: r.u32() } };
    case 0x25: return { operands: { syms: r.symlist() } };
    case 0x26: return { operands: { syms: r.symlist(), idx: r.u32() } };
    case 0x27: return { operands: { sym: r.symbol() } };
    case 0x28:
    case 0x29: {
      const child = parseFrame(r, r.version, 1);
      return { operands: {}, child };
    }
    case 0x2a: return { operands: { count: r.u32() } };
    case 0x2b: return { operands: { val: r.u64() } };
    case 0x2c: return { operands: {} };
    case 0x2d: {
      const count = r.u32();
      const rest = v > 11 ? r.u8() : 0;
      return { operands: { count, rest } };
    }
    case 0x2e: return { operands: { nargs: r.u32() } };
    case 0x2f: return { operands: {} };
    case 0x30: return { operands: { sym: r.symbol() } };
    case 0x31: return { operands: { a: r.u32(), b: r.u32() } };
    case 0x32: return { operands: { count: r.u32() } };
    case 0x33: return { operands: {} };
    case 0x34: return { operands: {} };
    case 0x35: return { operands: {} };
    case 0x36: return { operands: {} };
    case 0x37: return { operands: { mode: r.u8() } };
    case 0x38: return { operands: {} };
    case 0x39: return { operands: {} };
    case 0x3a: return { operands: { val: r.u32() } };
    case 0x3b: return { operands: { val: r.u64() } };
    case 0x3c: return { operands: { val: r.u64() } };
    case 0x3d: return { operands: {} };
    case 0x3e: return { operands: {} };
    case 0x3f: return { operands: { target: r.u32() } };
    case 0x40: return { operands: { target: r.u32() } };
    case 0x41: return { operands: { val: r.u8() } };
    case 0x42: return { operands: {} };
    default: throw new AdcError(`unhandled opcode ${op}`);
  }
}

function parseFrame(reader, parentVersion, depth = 0) {
  const start = reader.pos;
  const hasDebug = reader.u8() !== 0;
  const fver = reader.u8();
  const savedVersion = parentVersion ?? reader.version;
  reader.version = fver;

  let source = null;
    if (fver >= 9 && hasDebug) source = reader.symbol();
  const hasRest = fver > 11 ? reader.u8() !== 0 : false;

  const pc = reader.u32();
  const params = [];
  for (let i = 0; i < pc; i++) {
    params.push({ name: reader.symbol(), index: reader.u32() });
  }
  const cc = reader.u32();
  const captured = [];
  for (let i = 0; i < cc; i++) {
    captured.push({ name: reader.symbol(), index: reader.u32() });
  }
  const unknown = reader.u32();

  let stack;
  let local;
  let staticCount;
  if (fver < 11) {
    const varStorage = reader.u32();
    stack = reader.u32();
    local = varStorage;
    staticCount = varStorage;
  } else {
    stack = reader.u32();
    local = reader.u32();
    staticCount = reader.u32();
  }

  const nins = reader.u32();
  const instructions = [];
  for (let i = 0; i < nins; i++) {
    const line = hasDebug ? reader.u32() : 0;
    const op = reader.u8();
    if (!OPCODE_BY_VALUE.has(op)) {
      throw new AdcError(`unknown opcode 0x${op.toString(16)}`);
    }
    const { operands, child } = readOperands(reader, op);
    const ins = { line, op, operands };
    if (child) ins.child = child;
    instructions.push(ins);
  }

  const frame = {
    hasDebug,
    version: fver,
    source,
    hasRest,
    params,
    captured,
    unknown,
    stack,
    local,
    static: staticCount,
    instructions,
  };
  Object.defineProperty(frame, 'start', { value: start, enumerable: false });
  Object.defineProperty(frame, 'end', { value: reader.pos, enumerable: false });
  Object.defineProperty(frame, 'depth', { value: depth, enumerable: false });
  reader.version = savedVersion;
  return frame;
}

function auditSpans(spans, size) {
  const sorted = [...spans].sort((a, b) => a[0] - b[0]);
  const gaps = [];
  let overlaps = 0;
  let pos = 0;
  for (const [start, end] of sorted) {
    if (start > pos) gaps.push([pos, start]);
    else if (start < pos) overlaps++;
    if (end > pos) pos = end;
  }
  if (pos < size) gaps.push([pos, size]);
  return { gaps, overlaps };
}

export function parseModule(bytes) {
  if (!(bytes instanceof Uint8Array)) bytes = new Uint8Array(bytes);
  const reader = new ByteReader(bytes);
  const magic = Buffer.from(reader.raw(4)).toString('latin1');
  if (magic !== 'ADCH') throw new AdcError(`bad magic ${JSON.stringify(magic)}`);
  const versionText = Buffer.from(reader.raw(3)).toString('ascii');
  const version = Number.parseInt(versionText, 10);
  if (!Number.isInteger(version)) throw new AdcError(`bad version ${JSON.stringify(versionText)}`);
  reader.u8();
  reader.version = version;

  const symbols = [];
  if (version > 8) {
    const count = reader.varint();
    for (let i = 0; i < count; i++) {
      const len = reader.varint();
      symbols.push(decodeText(reader.raw(len), 9));
    }
  }
  reader.symbols = symbols;

  const root = parseFrame(reader, version, 0);
  if (reader.pos !== bytes.length) {
    throw new AdcError(`trailing bytes at ${reader.pos} of ${bytes.length}`);
  }
  const { gaps, overlaps } = auditSpans(reader.spans, bytes.length);
  return {
    magic,
    version,
    versionText,
    symbols,
    root,
    byteLength: bytes.length,
    coverage: { spans: reader.spans.length, gaps: gaps.length, overlaps },
  };
}

export function emitModule(ir, options = {}) {
  if (!ir || ir.magic !== 'ADCH') throw new AdcError('not an ADCH ModuleIR');
  const symbols = options.symbolOrder ? [...options.symbolOrder] : [...(ir.symbols ?? [])];
  const symbolMap = new Map();
  for (let i = symbols.length - 1; i >= 0; i--) symbolMap.set(symbols[i], i);
  const symbolIndexFor = (name) => {
    if (!symbolMap.has(name)) {
      throw new AdcError(`symbol not in table: ${JSON.stringify(name)}`);
    }
    return symbolMap.get(name);
  };

  const writer = new ByteWriter();
  writer.writeBytes(Buffer.from(ir.magic, 'ascii'));
  const versionText = options.versionText ?? ir.versionText ?? String(ir.version ?? 12).padStart(3, '0');
  if (!/^[0-9]{3}$/.test(versionText)) throw new AdcError(`bad version text ${versionText}`);
  writer.writeBytes(Buffer.from(versionText, 'ascii'));
  writer.u8(0);
  const version = Number.parseInt(versionText, 10);

  if (version > 8) {
    writer.varint(symbols.length);
    for (const sym of symbols) {
      const bytes = Buffer.from(sym, 'utf8');
      writer.varint(bytes.length);
      writer.writeBytes(bytes);
    }
  }

  const writeSymbol = (name) => {
    if (version >= 9) {
      writer.varint(symbolIndexFor(name));
    } else {
      const bytes = Buffer.from(name, 'latin1');
      writer.u16(bytes.length);
      writer.writeBytes(bytes);
    }
  };

  const writeSymlist = (list) => {
    writer.u32(list.length);
    for (const name of list) writeSymbol(name);
  };

  const writeFrame = (frame, parentVersion) => {
    const fver = frame.version ?? parentVersion;
    const hasDebug = Boolean(frame.hasDebug);
    writer.u8(hasDebug ? 1 : 0);
    writer.u8(fver);
    if (fver >= 9 && hasDebug) writeSymbol(frame.source);

    if (fver > 11) writer.u8(frame.hasRest ? 1 : 0);

    writer.u32(frame.params.length);
    for (const pair of frame.params) {
      writeSymbol(pair.name);
      writer.u32(pair.index);
    }
    writer.u32(frame.captured.length);
    for (const pair of frame.captured) {
      writeSymbol(pair.name);
      writer.u32(pair.index);
    }
    writer.u32(frame.unknown ?? 0);
    if (fver < 11) {
      writer.u32(frame.local ?? 0);
      writer.u32(frame.stack ?? 0);
    } else {
      writer.u32(frame.stack ?? 0);
      writer.u32(frame.local ?? 0);
      writer.u32(frame.static ?? 0);
    }

    writer.u32(frame.instructions.length);
    for (const ins of frame.instructions) {
      if (hasDebug) writer.u32(ins.line ?? 0);
      writer.u8(ins.op);
      writeOperands(writer, ins.op, ins.operands ?? {}, fver, writeSymbol, writeSymlist);
      if (CHILD_FRAME_OPS.has(ins.op)) writeFrame(ins.child, fver);
    }
  };

  writeFrame(ir.root, version);
  return writer.finish();
}

function writeOperands(writer, op, o, version, writeSymbol, writeSymlist) {
  switch (op) {
    case 0x00: writer.u32(o.count); break;
    case 0x01: break;
    case 0x02: writeSymbol(o.sym); break;
    case 0x03:
      if (version < 6) writeSymbol((o.syms ?? [])[0]);
      else writeSymlist(o.syms);
      break;
    case 0x04: writeSymbol(o.op); break;
    case 0x05: writeSymbol(o.op); break;
    case 0x06: writer.u32(o.nargs); break;
    case 0x07: writeSymbol(o.name); writeSymlist(o.bases); break;
    case 0x08: break;
    case 0x09: writer.u32(o.bits); break;
    case 0x0a:
    case 0x14: writeSymbol(o.name); break;
    case 0x0b:
      writeSymlist(o.mods);
      writeSymbol(o.name);
      if (version > 9) writeSymbol(o.extra);
      break;
    case 0x0c: writer.u32(o.val); break;
    case 0x0d:
    case 0x0e:
    case 0x0f: writer.u32(o.target); break;
    case 0x10: writer.u32(o.count); break;
    case 0x11: writeSymbol(o.sym); break;
    case 0x12:
    case 0x13: writer.u32(o.target); break;
    case 0x15: writeSymlist(o.syms); break;
    case 0x16:
    case 0x17:
    case 0x18: break;
    case 0x19: writer.u32(o.n); break;
    case 0x1a: break;
    case 0x1b: writer.u8(o.mode); break;
    case 0x1c: writeSymbol(o.sym); break;
    case 0x1d: writeSymbol(o.str); break;
    case 0x1e: writer.u32(o.n); break;
    case 0x1f: break;
    case 0x20: writer.u32(o.target); break;
    case 0x21:
    case 0x22: writeSymbol(o.op); break;
    case 0x23: writeSymlist(o.syms); break;
    case 0x24: writeSymlist(o.syms); writer.u32(o.idx); break;
    case 0x25: writeSymlist(o.syms); break;
    case 0x26: writeSymlist(o.syms); writer.u32(o.idx); break;
    case 0x27: writeSymbol(o.sym); break;
    case 0x28:
    case 0x29: break;
    case 0x2a: writer.u32(o.count); break;
    case 0x2b: writer.u64(o.val); break;
    case 0x2c: break;
    case 0x2d:
      writer.u32(o.count);
      if (version > 11) writer.u8(o.rest ?? 0);
      break;
    case 0x2e: writer.u32(o.nargs); break;
    case 0x2f: break;
    case 0x30: writeSymbol(o.sym); break;
    case 0x31: writer.u32(o.a); writer.u32(o.b); break;
    case 0x32: writer.u32(o.count); break;
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36: break;
    case 0x37: writer.u8(o.mode); break;
    case 0x38:
    case 0x39: break;
    case 0x3a: writer.u32(o.val); break;
    case 0x3b: writer.u64(o.val); break;
    case 0x3c: writer.u64(o.val); break;
    case 0x3d:
    case 0x3e: break;
    case 0x3f:
    case 0x40: writer.u32(o.target); break;
    case 0x41: writer.u8(o.val); break;
    case 0x42: break;
    default: throw new AdcError(`unhandled opcode ${op}`);
  }
}
