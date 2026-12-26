#!/usr/bin/env node
// Build deterministic function, symbol and script registries for GT Beyond.
// Usage: node tools/registry/build_registry.mjs [--out <dir>] [--quiet]
import { createRequire } from 'node:module';
import { existsSync, mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { dirname, join, relative, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseModule } from '../adhoc/lib/adc.mjs';
import { OPCODES } from '../adhoc/lib/opcodes.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const repoRoot = resolve(here, '..', '..');
const OPNAME = OPCODES.map((e) => e.name);

const TYPE_RE = /^(int|uint|long|ulong|float|double|void|nil|GuestPtr<[A-Za-z_][A-Za-z0-9_]*>)$/;

function mapType(raw) {
  let s = raw.trim();
  if (!s) return 'void';
  s = s.replace(/\b(register|static|extern|inline|__inline__|__attribute__\(\([^)]*\)\))\b/g, ' ').trim();
  s = s.replace(/\s+/g, ' ');
  if (s.includes('*') || s.includes('[') || /\bprobably\b/i.test(s)) return 'GuestPtr<void>';
  s = s.replace(/^(const|volatile|struct|enum|union|signed|unsigned)\s+/g, (m) => m);
  const norm = s.replace(/\s+/g, ' ').trim();
  switch (norm) {
    case 'void': return 'void';
    case 'float': case 'f32': return 'float';
    case 'double': case 'f64': return 'double';
    case 'long': case 'long long': case 's64': case 'int64_t': case 'longlong': return 'long';
    case 'unsigned long': case 'unsigned long long': case 'u64': case 'uint64_t': case 'ulong': case 'undefined8': return 'ulong';
    case 'unsigned int': case 'unsigned': case 'u32': case 'uint32_t': case 'uint': case 'undefined4': case 'undefined': case 'dword': case 'bool': case 'u16': case 'uint16_t': case 'u8': case 'uint8_t': case 'word': case 'byte': return 'uint';
    case 'int': case 'signed int': case 's32': case 'int32_t': case 's16': case 'int16_t': case 's8': case 'int8_t': case 'char': case 'schar': case 'uchar': case 'undefined1': case 'undefined2': case 'undefined5': case 'undefined6': case 'undefined7': case 'int3': case 'uint3': case 'int4': case 'uint4': return 'int';
    default:
      if (/^unsigned\b/.test(norm)) return 'uint';
      if (/^(signed\s+)?(char|short|int)\b/.test(norm)) return 'int';
      if (/^GuestPtr</.test(norm)) return norm;
      return 'int';
  }
}

function parseParamList(text) {
  const clean = text.trim();
  if (!clean || clean === 'void') return [];
  const parts = [];
  let depth = 0;
  let cur = '';
  for (const ch of clean) {
    if (ch === '(' || ch === '<' || ch === '[') depth++;
    else if (ch === ')' || ch === '>' || ch === ']') depth = Math.max(0, depth - 1);
    if (ch === ',' && depth === 0) {
      parts.push(cur);
      cur = '';
    } else cur += ch;
  }
  parts.push(cur);
  const out = [];
  for (let raw of parts) {
    let p = raw.trim();
    if (!p || p === 'void' || p === '...') continue;
    if (p.includes('(*') || p.includes('(* ') || /\(\s*\*\s*[A-Za-z_]\w*\s*\)/.test(p)) {
      out.push('GuestPtr<void>');
      continue;
    }
    p = p.replace(/\[[^\]]*\]/g, '*');
    // Strip a trailing parameter name (but not a type keyword or pointer marker).
    const parts2 = p.split(/\s+/);
    const keywords = new Set(['void', 'int', 'uint', 'long', 'unsigned', 'signed', 'short', 'char', 'float', 'double', 'const', 'volatile', 'struct', 'enum', 'union', 'bool', 'u8', 'u16', 'u32', 'u64', 's8', 's16', 's32', 's64', 'undefined', 'undefined1', 'undefined2', 'undefined4', 'undefined8', 'dword', 'word', 'byte', '*', 'restrict']);
    while (parts2.length > 1 && !parts2[parts2.length - 1].includes('*') && !keywords.has(parts2[parts2.length - 1])) {
      // last token looks like a parameter name if there is already a type token before it
      parts2.pop();
      if (parts2.length >= 1 && parts2[parts2.length - 1] !== '*' && !keywords.has(parts2[parts2.length - 1]) && parts2.length > 1) break;
    }
    p = parts2.join(' ');
    // If only a name remains without a type, fall back to uint.
    out.push(mapType(p));
  }
  return out;
}

function parseSignatureFromText(text, name) {
  const escaped = name.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
  const re = new RegExp(`(?:^|[\\n;])\\s*((?:(?:unsigned|signed|const|volatile|struct|enum)\\s+)*[A-Za-z_][A-Za-z0-9_]*(?:\\s+[A-Za-z_][A-Za-z0-9_]*)*(?:\\s*\\*)*)\\s*${escaped}\\s*\\(([^;{}]*)\\)\\s*(?:\\{|;)`, 'm');
  const m = re.exec(text);
  if (!m) return null;
  let ret = m[1].replace(/\b(GT_PSP|EBOOT|__inline__|inline|extern|static)\b/g, ' ').trim();
  // Drop leading comments/markers.
  ret = ret.replace(/^[^A-Za-z_]+/, '').trim();
  // Decompiled globals sometimes have "void" before comment; map best.
  const rs = mapType(ret);
  const args = parseParamList(m[2]);
  return { ret: rs, args };
}

function mapProtoTypeFromRewrite(s) {
  return parseParamList(s);
}

function collectSemanticSignatures() {
  const map = new Map();
  const byAddr = new Map();
  const roots = ['rewrite', 'src/include', 'src/core', 'src/script', 'src/ui', 'src/io', 'src/input', 'src/physics', 'src/race', 'src/garage'];
  const files = [];
  function walk(dir, depth = 0) {
    if (depth > 4 || !existsSync(dir)) return;
    let entries;
    try { entries = readdirSync(dir, { withFileTypes: true }); } catch { return; }
    for (const e of entries) {
      const p = join(dir, e.name);
      if (e.isDirectory()) walk(p, depth + 1);
      else if (/\.(c|h)$/.test(e.name)) files.push(p);
    }
  }
  for (const r of roots) walk(join(repoRoot, r));
  files.sort();
  // Rewrite headers and sources: parse prototypes by function name.
  const protoRe = /^(?:extern\s+|static\s+|__inline__\s+)?((?:(?:unsigned|signed|const|volatile|struct|enum)\s+)*[A-Za-z_][A-Za-z0-9_]*(?:\s*\*)*)(?:\s+|(?<=\*))([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*)\)\s*[;{]/gm;
  for (const file of files) {
    let text;
    try { text = readFileSync(file, 'utf8'); } catch { continue; }
    const header = text.slice(0, 300);
    const addrMatch = /(?:EBOOT|gtpsp|GT PSP)[^\n]*?0x([0-9A-Fa-f]{6,8})/.exec(header) || /^[^\n]*0x([0-9A-Fa-f]{6,8})/.exec(header);
    const fileAddr = addrMatch ? '0x' + addrMatch[1].toLowerCase().padStart(8, '0') : null;
    if (text.length > 400000) text = text.slice(0, 400000);
    let m;
    protoRe.lastIndex = 0;
    const protos = [];
    while ((m = protoRe.exec(text)) !== null) {
      const retRaw = m[1].trim();
      const name = m[2];
      if (name.length < 2 || ['if', 'for', 'while', 'switch', 'return', 'sizeof', 'typedef', 'struct'].includes(name)) continue;
      const retHead = retRaw.split(/\s+/)[0];
      if (['if', 'for', 'while', 'switch', 'return', 'sizeof', 'typedef', 'struct', 'else', 'do'].includes(retHead)) continue;
      if (retRaw.includes(';') || retRaw.includes('#') || retRaw.startsWith('//')) continue;
      const sig = { ret: mapType(retRaw.replace(/\b(GT_GARAGE_STATIC_ASSERT|GT_RETURN_INT|GT_RETURN_BOOL|GT_RETURN_FLOAT)\b/g, 'void')), args: parseParamList(m[3]) };
      protos.push({ name, sig });
      if (!map.has(name)) map.set(name, sig);
    }
    if (fileAddr && protos.length && !byAddr.has(fileAddr)) {
      const base = file.split(/[\\/]/).pop().replace(/\.(c|h)$/, '');
      const head = header.slice(0, 160);
      const preferred = protos.find((p) => p.name === base)
        || protos.find((p) => new RegExp('\\b' + p.name.replace(/[.*+?^${}()|[\]\\]/g, '\\$&') + '\\b').test(head))
        || protos.find((p) => !p.name.startsWith('fn_str_') && !p.name.startsWith('wrap_') && !p.name.startsWith('thunk_'))
        || protos[0];
      byAddr.set(fileAddr, { ...preferred.sig, name: preferred.name });
    }
  }
  return { map, byAddr };
}

function buildFunctions() {
  const lines = readFileSync(join(repoRoot, 'decomp/functions.jsonl'), 'utf8').split('\n').filter((l) => l.trim());
  const semanticAll = collectSemanticSignatures();
  const semantic = semanticAll.map;
  const semanticByAddr = semanticAll.byAddr;
  const entries = [];
  const nameCounts = new Map();
  for (const line of lines) {
    let fn;
    try { fn = JSON.parse(line); } catch { continue; }
    const addrNum = parseInt(fn.addr, 16);
    const addr = '0x' + addrNum.toString(16).padStart(8, '0');
    let name = fn.name || `FUN_${addrNum.toString(16).padStart(8, '0')}`;
    nameCounts.set(name, (nameCounts.get(name) || 0) + 1);
    entries.push({ fn, addr, addrNum, name });
  }
  // Disambiguate duplicate function names deterministically (keep first, suffix the rest).
  const usedNames = new Map();
  for (const e of entries) {
    if (nameCounts.get(e.name) > 1) {
      const n = (usedNames.get(e.name) || 0) + 1;
      usedNames.set(e.name, n);
      if (n > 1) e.uniqueName = `${e.name}@${e.addr}`;
      else e.uniqueName = e.name;
    } else e.uniqueName = e.name;
  }
  const out = [];
  for (const e of entries) {
    const fn = e.fn;
    let sig = semanticByAddr.get(e.addr) || semantic.get(e.name) || null;
    if (!sig) {
      const cfile = fn.c_file ? join(repoRoot, fn.c_file) : null;
      if (cfile && existsSync(cfile)) {
        let text;
        try {
          const fd = readFileSync(cfile, 'utf8');
          text = fd.slice(0, Math.min(fd.length, 6000));
        } catch { text = ''; }
        sig = parseSignatureFromText(text, e.name) || parseSignatureFromText(text, `FUN_${e.addrNum.toString(16).padStart(8, '0')}`);
      }
    }
    if (!sig) sig = { ret: 'int', args: [] };
    if (!TYPE_RE.test(sig.ret)) sig.ret = 'int';
    sig.args = (sig.args || []).map((t) => (TYPE_RE.test(t) ? t : 'int'));
    const aliases = [];
    if (e.uniqueName !== e.name) aliases.push(e.name);
    const sem = semanticByAddr.get(e.addr);
    if (sem && sem.name && sem.name !== e.uniqueName) aliases.push(sem.name);
    // Keep aliases sorted and unique.
    const aliasSet = new Set(aliases);
    const entry = {
      addr: e.addr,
      size: Number.isFinite(Number(fn.size)) ? Number(fn.size) : 0,
      name: e.uniqueName,
      aliases: [...aliasSet].sort(),
      source: fn.c_file || fn.source_file || 'decomp/functions.jsonl',
      signature: { ret: sig.ret, args: sig.args },
    };
    out.push(entry);
  }
  out.sort((a, b) => parseInt(a.addr, 16) - parseInt(b.addr, 16));
  // Final uniqueness guard.
  const names = new Set();
  for (const e of out) {
    if (names.has(e.name)) e.name = `${e.name}@${e.addr}`;
    names.add(e.name);
  }
  return out;
}

function buildSymbols(functions) {
  const map = new Map();
  const strings = new Map();
  try {
    for (const line of readFileSync(join(repoRoot, 'decomp/strings.jsonl'), 'utf8').split('\n')) {
      if (!line.trim()) continue;
      try {
        const s = JSON.parse(line);
        if (s.address && typeof s.string === 'string') strings.set(s.address.toLowerCase(), s);
      } catch {}
    }
  } catch {}
  for (const line of readFileSync(join(repoRoot, 'decomp/functions.jsonl'), 'utf8').split('\n')) {
    if (!line.trim()) continue;
    let fn;
    try { fn = JSON.parse(line); } catch { continue; }
    const refs = fn.data_refs || {};
    for (const [addrRaw, ref] of Object.entries(refs)) {
      const addrNum = parseInt(addrRaw, 16);
      if (!Number.isFinite(addrNum)) continue;
      const key = '0x' + addrNum.toString(16).padStart(8, '0');
      const prev = map.get(key);
      const size = Number(ref.len || 0) || (prev?.size || 0);
      const dt = ref.dt || prev?.dt || 'undefined4';
      if (!prev) map.set(key, { addrNum, addr: key, dt, size, refs: 1 });
      else { prev.size = Math.max(prev.size, size); prev.refs++; }
    }
  }
  const out = [];
  for (const [, s] of map) {
    const dt = String(s.dt || '')
      .replace(/\s+/g, ' ')
      .trim();
    let type = 'uint';
    if (dt.includes('*') || dt === 'pointer') type = 'GuestPtr<void>';
    else if (/float/.test(dt)) type = 'float';
    else if (/double/.test(dt)) type = 'double';
    else if (/undefined1|byte|char|bool/.test(dt)) type = 'int';
    else if (/undefined8|uint64|qword/.test(dt)) type = 'ulong';
    else type = 'uint';
    const str = strings.get(s.addr.toLowerCase());
    const name = str ? `STR_${s.addr.slice(2).toUpperCase()}` : `DAT_${s.addr.slice(2).toUpperCase()}`;
    out.push({ name, addr: s.addr, type, size: s.size || 4 });
  }
  // Include string symbols without data_refs too (dedupe by address+name).
  const have = new Set(out.map((x) => `${x.addr}:${x.name}`));
  for (const [addrL, s] of strings) {
    const addrNum = parseInt(addrL, 16);
    const addr = '0x' + addrNum.toString(16).padStart(8, '0');
    const name = `STR_${addr.slice(2).toUpperCase()}`;
    if (have.has(`${addr}:${name}`)) continue;
    out.push({ name, addr, type: 'GuestPtr<void>', size: Math.max(1, Buffer.byteLength(s.string || '', 'utf8') + 1) });
  }
  out.sort((a, b) => parseInt(a.addr, 16) - parseInt(b.addr, 16) || a.name.localeCompare(b.name));
  return out;
}

function walkFiles(dir, pred, out = []) {
  if (!existsSync(dir)) return out;
  let entries;
  try { entries = readdirSync(dir, { withFileTypes: true }); } catch { return out; }
  for (const e of entries) {
    const p = join(dir, e.name);
    if (e.isDirectory()) walkFiles(p, pred, out);
    else if (pred(p, e.name)) out.push(p);
  }
  return out;
}

function collectFrameNames(ir) {
  const symbols = new Set();
  const functions = new Set();
  const methods = new Set();
  const classes = new Set();
  // symbol table entries already include logical names and qualified `Class::method`.
  for (const s of ir.symbols || []) {
    if (typeof s === 'string' && s) symbols.add(s);
    if (typeof s === 'string' && s.includes('::')) methods.add(s);
  }
  function walk(frame) {
    if (!frame) return;
    for (const ins of frame.instructions || []) {
      const op = OPNAME[ins.op] || '';
      if (op === 'FUNCTION_DEFINE' || op === 'METHOD_DEFINE' || op === 'CLASS_DEFINE' || op === 'MODULE_DEFINE') {
        const syms = ins.operands?.syms || (ins.operands?.sym ? [ins.operands.sym] : []);
        for (const s of syms) {
          if (!s) continue;
          if (op === 'FUNCTION_DEFINE' || op === 'MODULE_DEFINE') functions.add(s);
          else if (op === 'METHOD_DEFINE') { methods.add(s); if (s.includes('::')) methods.add(s); }
          else if (op === 'CLASS_DEFINE') classes.add(s);
        }
      }
      if (ins.child) walk(ins.child);
    }
  }
  walk(ir.root);
  return { symbols: [...symbols].sort(), functions: [...functions].sort(), methods: [...methods].sort(), classes: [...classes].sort() };
}

function buildScripts() {
  const adcRoot = join(repoRoot, 'extracted/vol');
  const files = walkFiles(adcRoot, (p, n) => n.endsWith('.adc')).sort();
  const scripts = [];
  for (const file of files) {
    const rel = relative(adcRoot, file).replace(/\\/g, '/');
    const modulePath = rel.replace(/\.adc$/, '');
    let ir = null;
    let error = null;
    try {
      ir = parseModule(new Uint8Array(readFileSync(file)));
    } catch (e) {
      error = String(e.message || e);
    }
    const names = ir ? collectFrameNames(ir) : { symbols: [], functions: [], methods: [], classes: [] };
    const baseSymbol = modulePath.split('/').pop();
    const targets = new Set([modulePath, baseSymbol, ...names.symbols]);
    for (const fn of names.functions) targets.add(`${modulePath}::${fn}`);
    for (const m of names.methods) targets.add(`${modulePath}::${m}`);
    scripts.push({
      module: modulePath,
      path: rel,
      source: ir?.root?.source || null,
      bytes: ir?.byteLength ?? null,
      symbols: names.symbols,
      classes: names.classes,
      methods: names.methods,
      functions: names.functions,
      patch_targets: [...targets].sort(),
      ...(error ? { error } : {}),
    });
  }
  scripts.sort((a, b) => a.path.localeCompare(b.path));
  return { scripts };
}

export function buildAll() {
  const functions = buildFunctions();
  const symbols = buildSymbols(functions);
  const scripts = buildScripts();
  return {
    functions: { count: functions.length, entries: functions },
    symbols: { count: symbols.length, entries: symbols },
    scripts,
  };
}

export function writeRegistry(outDir) {
  const data = buildAll();
  mkdirSync(outDir, { recursive: true });
  writeFileSync(join(outDir, 'functions.json'), JSON.stringify(data.functions, null, 2) + '\n');
  writeFileSync(join(outDir, 'symbols.json'), JSON.stringify(data.symbols, null, 2) + '\n');
  writeFileSync(join(outDir, 'scripts.json'), JSON.stringify(data.scripts, null, 2) + '\n');
  return { ...data, outDir };
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const args = process.argv.slice(2);
  let outDir = join(repoRoot, 'registry');
  for (let i = 0; i < args.length; i++) {
    if (args[i] === '--out' && i + 1 < args.length) outDir = resolve(args[++i]);
  }
  const result = writeRegistry(outDir);
  if (!args.includes('--quiet')) {
    console.log(`registry: functions=${result.functions.count} symbols=${result.symbols.count} scripts=${result.scripts.scripts.length} out=${outDir}`);
  }
}
