// Layout-only Adhoc v12 annotations embedded in gtts decompile output TS.
// No instruction stream is stored: only module symbol order, frame layout,
// per-instruction line numbers, jump indices and operand encoding details.
import { createHash } from 'node:crypto';
import { Buffer } from 'node:buffer';
import { CHILD_FRAME_OPS } from './ir.mjs';

const HEADER = '/*@gtts v2';
const FOOTER = '@gtts*/';
const EXTRACT_RE = /^\/\*@gtts v2\r?\n([A-Za-z0-9+/=\r\n]+?)\r?\n@gtts\*\/\r?\n?/;

export function sha256Hex(text) {
  return createHash('sha256').update(text, 'utf8').digest('hex');
}

export function encodeAnnotation(ir, body) {
  const payload = {
    format: 'gtts-v2',
    bodyHash: sha256Hex(body),
    module: { version: ir.version, versionText: ir.versionText },
    symbolOrder: [...ir.symbols],
    root: layoutTree(ir.root),
  };
  const json = JSON.stringify(payload, (k, v) => (typeof v === 'bigint' ? v.toString() : v));
  return Buffer.from(json, 'utf8').toString('base64');
}

export function embedAnnotation(body, ir) {
  return `${HEADER}\n${encodeAnnotation(ir, body)}\n${FOOTER}\n${body}`;
}

export function extractAnnotation(sourceText) {
  const match = sourceText.match(EXTRACT_RE);
  if (!match) return null;
  let payload;
  try {
    const b64 = match[1].replace(/\s+/g, '');
    payload = JSON.parse(Buffer.from(b64, 'base64').toString('utf8'));
  } catch (err) {
    return { annotation: true, valid: false, hashMatches: false, error: String(err), body: sourceText };
  }
  const body = sourceText.slice(match[0].length);
  return { annotation: true, valid: true, payload, body, hashMatches: payload.bodyHash === sha256Hex(body) };
}

function lastSym(syms) {
  return syms[syms.length - 1];
}

function layoutTree(frame) {
  const slots = Object.create(null);
  const attrs = Object.create(null);
  const enc = Object.create(null);
  const jumps = [];
  const lines = [];
  frame.instructions.forEach((ins, idx) => {
    lines.push(ins.line ?? 0);
    const o = ins.operands || {};
    if (ins.op === 0x24 || ins.op === 0x26) {
      const key = lastSym(o.syms);
      const val = { syms: [...o.syms], idx: o.idx };
      if (!Object.hasOwn(slots, key)) slots[key] = val;
      else if (JSON.stringify(slots[key]) !== JSON.stringify(val)) enc[idx] = { kind: 'slot', syms: [...o.syms], idx: o.idx };
    } else if (ins.op === 0x25 || ins.op === 0x03) {
      const key = lastSym(o.syms);
      if (o.syms.length > 1) {
        if (!Object.hasOwn(attrs, key)) attrs[key] = [...o.syms];
        else if (JSON.stringify(attrs[key]) !== JSON.stringify(o.syms)) enc[idx] = { kind: 'attr', syms: [...o.syms] };
      }
    }
    if (o.target !== undefined) jumps.push([idx, o.target >>> 0]);
  });
  const children = [];
  for (const ins of frame.instructions) {
    if (ins.child) children.push(layoutTree(ins.child));
  }
  return {
    layout: {
      hasDebug: frame.hasDebug,
      version: frame.version,
      source: frame.source,
      hasRest: frame.hasRest,
      params: frame.params.map((p) => [p.name, p.index]),
      captured: frame.captured.map((p) => [p.name, p.index]),
      unknown: frame.unknown,
      stack: frame.stack,
      local: frame.local,
      static: frame.static,
    },
    lines,
    jumps,
    slots,
    attrs,
    enc,
    children,
  };
}

function applyFrame(frame, tree) {
  if (!tree || !Array.isArray(tree.lines) || tree.lines.length !== frame.instructions.length) return false;
  const layout = tree.layout || {};
  frame.hasDebug = Boolean(layout.hasDebug);
  frame.version = layout.version;
  frame.source = layout.source;
  frame.hasRest = Boolean(layout.hasRest);
  frame.params = (layout.params || []).map(([name, index]) => ({ name, index }));
  frame.captured = (layout.captured || []).map(([name, index]) => ({ name, index }));
  frame.unknown = layout.unknown;
  frame.stack = layout.stack;
  frame.local = layout.local;
  frame.static = layout.static;
  const jumpSet = new Set();
  for (const [idx, target] of tree.jumps || []) {
    const ins = frame.instructions[idx];
    if (!ins || !ins.operands || ins.operands.target === undefined) return false;
    ins.operands.target = target;
    jumpSet.add(idx);
  }
  for (let i = 0; i < frame.instructions.length; i++) {
    const ins = frame.instructions[i];
    if (ins.operands && ins.operands.target !== undefined && !jumpSet.has(i)) return false;
  }
  for (let i = 0; i < frame.instructions.length; i++) {
    const ins = frame.instructions[i];
    const o = ins.operands || {};
    ins.line = tree.lines[i] ?? 0;
    const e = tree.enc && tree.enc[i];
    if (e && e.kind === 'slot') {
      o.syms = [...e.syms];
      o.idx = e.idx;
    } else if (e && e.kind === 'attr') {
      o.syms = [...e.syms];
    } else if (ins.op === 0x24 || ins.op === 0x26) {
      const syms = o.syms || [];
      const slotKey = syms[syms.length - 1];
      const s = tree.slots && Object.hasOwn(tree.slots, slotKey) ? tree.slots[slotKey] : null;
      if (s) {
        o.syms = [...s.syms];
        o.idx = s.idx;
      }
    } else if (ins.op === 0x25 || ins.op === 0x03) {
      const syms = o.syms || [];
      const attrKey = syms[syms.length - 1];
      const a = tree.attrs && Object.hasOwn(tree.attrs, attrKey) ? tree.attrs[attrKey] : null;
      if (a) o.syms = [...a];
    }
  }
  const childIns = frame.instructions.filter((ins) => ins.child);
  if (childIns.length !== (tree.children || []).length) return false;
  for (let k = 0; k < childIns.length; k++) {
    if (!applyFrame(childIns[k].child, tree.children[k])) return false;
  }
  return true;
}

export function applyAnnotation(ir, payload) {
  if (!payload || payload.format !== 'gtts-v2' || !payload.root) {
    return { ok: false, reason: 'annotation format mismatch' };
  }
  if (!applyFrame(ir.root, payload.root)) {
    return { ok: false, reason: 'annotation structure mismatch' };
  }
  return { ok: true };
}
