#!/usr/bin/env python3
"""Disassembler for Gran Turismo PSP Adhoc v12 (ADCH012) .adc files.

Format facts come from the EBOOT:
file loader 0x002987b8, frame reader 0x0028d09c, instruction factory
0x002a9b10, opcode name table 0x4db950, operand readers via instruction
object vtable slot +0x18, execution handlers via vtable slot +0x14.

Usage:
  python3 tools/adhoc/adc_dump.py              # all .adc under extracted/vol
  python3 tools/adhoc/adc_dump.py FILE [FILE]  # selected files
Options:
  --out-dir DIR   output directory (default work/adhoc/listings)
  --audit FILE    byte-coverage TSV (default work/adhoc/adc_audit.tsv when no files are named)
  --stdout        print selected listings instead of writing files
"""

from __future__ import annotations

import argparse
import glob
import os
import struct
import sys

# (opcode, name, execution handler ELF address), from EBOOT table 0x4db950
OPNAMES = [
    (0x00, 'ARRAY_CONST_OLD', 0x0041c6dc),
    (0x01, 'ASSIGN_OLD', 0x0041c1ac),
    (0x02, 'ATTRIBUTE_DEFINE', 0x0041dc84),
    (0x03, 'ATTRIBUTE_PUSH', 0x0041c838),
    (0x04, 'BINARY_ASSIGN_OPERATOR', 0x0041c224),
    (0x05, 'BINARY_OPERATOR', 0x0041c318),
    (0x06, 'CALL', 0x0041c9f0),
    (0x07, 'CLASS_DEFINE', 0x0041f158),
    (0x08, 'EVAL', 0x0041c16c),
    (0x09, 'FLOAT_CONST', 0x0041ca90),
    (0x0a, 'FUNCTION_DEFINE', 0x0041f3d0),
    (0x0b, 'IMPORT', 0x0041d8d0),
    (0x0c, 'INT_CONST', 0x0041c7b0),
    (0x0d, 'JUMP', 0x0041d87c),
    (0x0e, 'JUMP_IF_TRUE', 0x0041d7f4),
    (0x0f, 'JUMP_IF_FALSE', 0x0041d76c),
    (0x10, 'LIST_ASSIGN_OLD', 0x0041dd48),
    (0x11, 'LOCAL_DEFINE', 0x0041b758),
    (0x12, 'LOGICAL_AND_OLD', 0x0041d6a4),
    (0x13, 'LOGICAL_OR_OLD', 0x0041d5dc),
    (0x14, 'METHOD_DEFINE', 0x0041f660),
    (0x15, 'MODULE_DEFINE', 0x0041f080),
    (0x16, 'NIL_CONST', 0x0041c38c),
    (0x17, 'NOP', 0x0041b7a0),
    (0x18, 'POP_OLD', 0x0041dc38),
    (0x19, 'PRINT', 0x0041cad0),
    (0x1a, 'REQUIRE', 0x0041e7fc),
    (0x1b, 'SET_STATE_OLD', 0x0041b7d8),
    (0x1c, 'STATIC_DEFINE', 0x0041c4ec),
    (0x1d, 'STRING_CONST', 0x0041c7f4),
    (0x1e, 'STRING_PUSH', 0x0041eb54),
    (0x1f, 'THROW', 0x0041b808),
    (0x20, 'TRY_CATCH', 0x0041f3c0),
    (0x21, 'UNARY_ASSIGN_OPERATOR', 0x0041c540),
    (0x22, 'UNARY_OPERATOR', 0x0041c66c),
    (0x23, 'UNDEF', 0x0041b830),
    (0x24, 'VARIABLE_PUSH', 0x0041fe60),
    (0x25, 'ATTRIBUTE_EVAL', 0x0041c0c8),
    (0x26, 'VARIABLE_EVAL', 0x0041cb4c),
    (0x27, 'SOURCE_FILE', 0x0041bb04),
    (0x28, 'FUNCTION_CONST', 0x0041f8f0),
    (0x29, 'METHOD_CONST', 0x0041fb9c),
    (0x2a, 'MAP_CONST_OLD', 0x0041c910),
    (0x2b, 'LONG_CONST', 0x0041cf54),
    (0x2c, 'ASSIGN', 0x0041c060),
    (0x2d, 'LIST_ASSIGN', 0x0041e1b0),
    (0x2e, 'CALL_OLD', 0x0041cf98),
    (0x2f, 'OBJECT_SELECTOR', 0x0041bfdc),
    (0x30, 'SYMBOL_CONST', 0x0041d048),
    (0x31, 'LEAVE', 0x0041bb10),
    (0x32, 'ARRAY_CONST', 0x0041dac0),
    (0x33, 'ARRAY_PUSH', 0x0041e5fc),
    (0x34, 'MAP_CONST', 0x0041d0dc),
    (0x35, 'MAP_INSERT', 0x0041bf70),
    (0x36, 'POP', 0x0041dc08),
    (0x37, 'SET_STATE', 0x0041dba8),
    (0x38, 'VOID_CONST', 0x0041d118),
    (0x39, 'ASSIGN_POP', 0x0041db34),
    (0x3a, 'UINT_CONST', 0x0041d1d0),
    (0x3b, 'ULONG_CONST', 0x0041d214),
    (0x3c, 'DOUBLE_CONST', 0x0041d258),
    (0x3d, 'ELEMENT_PUSH', 0x0041d29c),
    (0x3e, 'ELEMENT_EVAL', 0x0041be90),
    (0x3f, 'LOGICAL_AND', 0x0041d548),
    (0x40, 'LOGICAL_OR', 0x0041d4b4),
    (0x41, 'BOOL_CONST', 0x0041d2fc),
    (0x42, 'MODULE_CONSTRUCTOR', 0x0041f038),
]

OPINFO = {op: (name, handler) for op, name, handler in OPNAMES}

class Reader:
    def __init__(self, data, spans):
        self.data = data
        self.pos = 0
        self.spans = spans
        self.version = 12
        self.symbols = []

    def _take(self, n):
        start = self.pos
        end = start + n
        if end > len(self.data):
            raise ValueError('short read at 0x%x (%d bytes needed)' % (start, n))
        self.pos = end
        self.spans.append((start, end))
        return self.data[start:end]

    def u8(self):
        return self._take(1)[0]

    def u16(self):
        return struct.unpack('<H', self._take(2))[0]

    def u32(self):
        return struct.unpack('<I', self._take(4))[0]

    def u64(self):
        return struct.unpack('<Q', self._take(8))[0]

    def raw(self, n):
        return self._take(n)

    def varint(self):
        first = self.u8()
        value = first
        mask = 0x80
        while value & mask:
            value = ((value - mask) << 8) | self.u8()
            mask <<= 7
        return value

    def symbol(self):
        if self.version >= 9:
            idx = self.varint()
            if idx >= len(self.symbols):
                raise ValueError('symbol index %d out of range (%d symbols)' % (idx, len(self.symbols)))
            return self.symbols[idx]
        n = self.u16()
        return self.raw(n).decode('latin1')

    def symlist(self):
        n = self.u32()
        return [self.symbol() for _ in range(n)]

class ParseError(Exception):
    pass

def parse_frame(r, depth=0, parent_version=None):
    start = r.pos
    has_debug = r.u8()
    fver = r.u8()
    saved_version = parent_version if parent_version is not None else r.version
    r.version = fver
    if fver < 9:
        source = '(default)'
    elif has_debug != 0:
        source = r.symbol()
    else:
        source = ''
    has_rest = r.u8() != 0 if fver > 11 else False
    pc = r.u32()
    params = [(r.symbol(), r.u32()) for _ in range(pc)]
    cc = r.u32()
    captured = [(r.symbol(), r.u32()) for _ in range(cc)]
    unknown = r.u32()
    if fver < 11:
        var_storage = r.u32()
        stack_size = r.u32()
        local_count = var_storage
        static_count = var_storage
    else:
        stack_size = r.u32()
        local_count = r.u32()
        static_count = r.u32()
    nins = r.u32()
    rec = {
        'start': start, 'end': start, 'depth': depth, 'version': fver,
        'has_debug': bool(has_debug), 'source': source, 'has_rest': has_rest,
        'params': params, 'captured': captured, 'unknown': unknown,
        'stack': stack_size, 'local': local_count, 'static': static_count,
        'nins': nins, 'insns': [], 'children': [],
    }
    for i in range(nins):
        ins_start = r.pos
        line = r.u32() if has_debug else 0
        op_byte = r.u8()
        if op_byte not in OPINFO:
            raise ParseError('unknown opcode 0x%02x at 0x%x' % (op_byte, r.pos - 1))
        operands, child = parse_operands(r, op_byte)
        rec['insns'].append({
            'idx': i, 'start': ins_start, 'end': r.pos, 'line': line,
            'op': op_byte, 'operands': operands,
        })
        if child is not None:
            rec['children'].append((i, child))
    rec['end'] = r.pos
    r.version = saved_version
    return rec

def parse_operands(r, op):
    v = r.version
    if op == 0x00: return {'count': r.u32()}, None
    if op == 0x01: return {}, None
    if op == 0x02: return {'sym': r.symbol()}, None
    if op == 0x03:
        if v < 6:
            return {'syms': [r.symbol()]}, None
        return {'syms': r.symlist()}, None
    if op == 0x04: return {'op': r.symbol()}, None
    if op == 0x05: return {'op': r.symbol()}, None
    if op == 0x06: return {'nargs': r.u32()}, None
    if op == 0x07: return {'name': r.symbol(), 'bases': r.symlist()}, None
    if op == 0x08: return {}, None
    if op == 0x09: return {'bits': r.u32()}, None
    if op in (0x0a, 0x14):
        name = r.symbol()
        child = parse_frame(r, 0, r.version)
        return {'name': name}, child
    if op == 0x0b:
        mods = r.symlist()
        name = r.symbol()
        extra = r.symbol() if v > 9 else None
        return {'mods': mods, 'name': name, 'extra': extra}, None
    if op == 0x0c: return {'val': r.u32()}, None
    if op == 0x0d: return {'target': r.u32()}, None
    if op == 0x0e: return {'target': r.u32()}, None
    if op == 0x0f: return {'target': r.u32()}, None
    if op == 0x10: return {'count': r.u32()}, None
    if op == 0x11: return {'sym': r.symbol()}, None
    if op == 0x12: return {'target': r.u32()}, None
    if op == 0x13: return {'target': r.u32()}, None
    if op == 0x15: return {'syms': r.symlist()}, None
    if op == 0x16: return {}, None
    if op == 0x17: return {}, None
    if op == 0x18: return {}, None
    if op == 0x19: return {'n': r.u32()}, None
    if op == 0x1a: return {}, None
    if op == 0x1b: return {'mode': r.u8()}, None
    if op == 0x1c: return {'sym': r.symbol()}, None
    if op == 0x1d: return {'str': r.symbol()}, None
    if op == 0x1e: return {'n': r.u32()}, None
    if op == 0x1f: return {}, None
    if op == 0x20: return {'target': r.u32()}, None
    if op == 0x21: return {'op': r.symbol()}, None
    if op == 0x22: return {'op': r.symbol()}, None
    if op == 0x23: return {'syms': r.symlist()}, None
    if op == 0x24: return {'syms': r.symlist(), 'idx': r.u32()}, None
    if op == 0x25: return {'syms': r.symlist()}, None
    if op == 0x26: return {'syms': r.symlist(), 'idx': r.u32()}, None
    if op == 0x27: return {'sym': r.symbol()}, None
    if op in (0x28, 0x29):
        child = parse_frame(r, 0, r.version)
        return {}, child
    if op == 0x2a: return {'count': r.u32()}, None
    if op == 0x2b: return {'val': r.u64()}, None
    if op == 0x2c: return {}, None
    if op == 0x2d:
        count = r.u32()
        rest = r.u8() if v > 11 else 0
        return {'count': count, 'rest': rest}, None
    if op == 0x2e: return {'nargs': r.u32()}, None
    if op == 0x2f: return {}, None
    if op == 0x30: return {'sym': r.symbol()}, None
    if op == 0x31: return {'a': r.u32(), 'b': r.u32()}, None
    if op == 0x32: return {'count': r.u32()}, None
    if op == 0x33: return {}, None
    if op == 0x34: return {}, None
    if op == 0x35: return {}, None
    if op == 0x36: return {}, None
    if op == 0x37: return {'mode': r.u8()}, None
    if op == 0x38: return {}, None
    if op == 0x39: return {}, None
    if op == 0x3a: return {'val': r.u32()}, None
    if op == 0x3b: return {'val': r.u64()}, None
    if op == 0x3c: return {'val': r.u64()}, None
    if op == 0x3d: return {}, None
    if op == 0x3e: return {}, None
    if op == 0x3f: return {'target': r.u32()}, None
    if op == 0x40: return {'target': r.u32()}, None
    if op == 0x41: return {'val': r.u8()}, None
    if op == 0x42: return {}, None
    raise ParseError('unhandled opcode 0x%02x' % op)

def fmt_syms(syms):
    return '[' + ', '.join(repr(s) for s in syms) + ']'

def fmt_operands(rec, ins):
    op = ins['op']
    o = ins['operands']
    nins = rec['nins']
    parts = []
    for key, val in o.items():
        if key == 'sym' or key == 'str' or key == 'op':
            parts.append('%s=%r' % (key, val))
        elif key == 'syms' or key == 'bases' or key == 'mods':
            parts.append('%s=%s' % (key, fmt_syms(val)))
        elif key == 'extra':
            parts.append('%s=%r' % (key, val))
        elif key == 'bits':
            f = struct.unpack('<f', struct.pack('<I', val))[0]
            parts.append('float=%g (0x%08x)' % (f, val))
        elif key == 'val':
            if op == 0x0c:
                sv = val - 0x100000000 if val & 0x80000000 else val
                parts.append('int=%d (0x%08x)' % (sv, val))
            elif op == 0x3a:
                parts.append('uint=%d (0x%08x)' % (val, val))
            elif op == 0x2b:
                sv = val - 0x10000000000000000 if val & 0x8000000000000000 else val
                parts.append('long=%d (0x%x)' % (sv, val))
            elif op == 0x3b:
                parts.append('ulong=%d (0x%x)' % (val, val))
            elif op == 0x3c:
                dv = struct.unpack('<d', struct.pack('<Q', val))[0]
                parts.append('double=%r (0x%016x)' % (dv, val))
            elif op == 0x41:
                parts.append('bool=%s (%d)' % ('true' if val else 'false', val))
            else:
                parts.append('%s=%d (0x%x)' % (key, val, val))
        elif key == 'target':
            note = ''
            if 0 <= val < nins:
                note = ' -> #%d' % val
            parts.append('target=%d%s' % (val, note))
        else:
            parts.append('%s=%r' % (key, val))
    return ' '.join(parts)

def count_tree(rec):
    frames = 1
    insns = len(rec['insns'])
    for _, child in rec['children']:
        f, i = count_tree(child)
        frames += f
        insns += i
    return frames, insns

def render_frame(lines, rec, depth=0):
    ind = '  ' * depth
    params = ', '.join('%r->%d' % (n, ix) for n, ix in rec['params'])
    capped = ', '.join('%r->%d' % (n, ix) for n, ix in rec['captured'])
    lines.append('%s; frame depth=%d version=%d debug=%d src=%r rest=%d bytes=0x%x..0x%x' % (
        ind, depth, rec['version'], rec['has_debug'], rec['source'], rec['has_rest'], rec['start'], rec['end']))
    lines.append('%s;   stack=%d local=%d static=%d unknown=%d insns=%d params=[%s] captured=[%s]' % (
        ind, rec['stack'], rec['local'], rec['static'], rec['unknown'], rec['nins'], params, capped))
    kids = dict(rec['children'])
    for ins in rec['insns']:
        name, _ = OPINFO[ins['op']]
        text = fmt_operands(rec, ins)
        lines.append('%s %04d @%04x L%04d %02x %-24s %s' % (
            ind, ins['idx'], ins['start'], ins['line'], ins['op'], name, text))
        child = kids.get(ins['idx'])
        if child is not None:
            render_frame(lines, child, depth + 1)

def audit_spans(spans, size):
    spans = sorted(spans)
    gaps = []
    overlaps = 0
    pos = 0
    for start, end in spans:
        if start > pos:
            gaps.append((pos, start))
        elif start < pos:
            overlaps += 1
        if end > pos:
            pos = end
    if pos < size:
        gaps.append((pos, size))
    return gaps, overlaps

def parse_adc(path):
    data = open(path, 'rb').read()
    spans = []
    r = Reader(data, spans)
    magic = r.raw(4)
    if magic != b'ADCH':
        raise ParseError('bad magic %r' % magic)
    vtext = r.raw(3)
    r.u8()
    try:
        version = int(vtext.decode('ascii'))
    except Exception:
        raise ParseError('bad version bytes %r' % vtext)
    r.version = version
    if version > 8:
        count = r.varint()
        syms = []
        for _ in range(count):
            n = r.varint()
            raw = r.raw(n)
            try:
                syms.append(raw.decode('utf-8'))
            except Exception:
                syms.append(raw.decode('latin1'))
        r.symbols = syms
    else:
        r.symbols = []
    root = parse_frame(r, 0, version)
    if r.pos != len(data):
        raise ParseError('trailing bytes: consumed at 0x%x of 0x%x' % (r.pos, len(data)))
    gaps, overlaps = audit_spans(spans, len(data))
    return {
        'path': path, 'data': data, 'version': version, 'symbols': r.symbols,
        'root': root, 'spans': spans, 'gaps': gaps, 'overlaps': overlaps,
    }

def make_listing(parsed, relpath):
    lines = []
    lines.append('; adc_dump.py listing: %s' % relpath)
    lines.append('; bytes=%d header_version=%d symbols=%d' % (
        len(parsed['data']), parsed['version'], len(parsed['symbols'])))
    lines.append('; symbol table:')
    for i, s in enumerate(parsed['symbols']):
        lines.append(';   [%4d] %r' % (i, s))
    render_frame(lines, parsed['root'], 0)
    if parsed['gaps']:
        lines.append('; ERROR gaps: %r' % (parsed['gaps'],))
    if parsed['overlaps']:
        lines.append('; ERROR overlaps: %d' % parsed['overlaps'])
    lines.append('; audit: bytes=%d spans=%d gaps=%d overlaps=%d' % (
        len(parsed['data']), len(parsed['spans']), len(parsed['gaps']), parsed['overlaps']))
    return '\n'.join(lines) + '\n'

def main(argv=None):
    root_dir = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    ap = argparse.ArgumentParser(description='Disassemble GT PSP Adhoc .adc bytecode')
    ap.add_argument('files', nargs='*', help='adc files (default: all under extracted/vol)')
    ap.add_argument('--out-dir', default=os.path.join(root_dir, 'work', 'adhoc', 'listings'))
    ap.add_argument('--audit')
    ap.add_argument('--stdout', action='store_true')
    args = ap.parse_args(argv)

    if args.files:
        files = [os.path.abspath(p) for p in args.files]
    else:
        args.audit = args.audit or os.path.join(root_dir, 'work', 'adhoc', 'adc_audit.tsv')
        files = sorted(glob.glob(os.path.join(root_dir, 'extracted', 'vol', '**', '*.adc'), recursive=True))

    rows = []
    failed = 0
    for path in files:
        try:
            parsed = parse_adc(path)
            rel = os.path.relpath(path, root_dir)
            listing = make_listing(parsed, rel)
            frames, insns = count_tree(parsed['root'])
            ok = not parsed['gaps'] and parsed['overlaps'] == 0 and len(parsed['spans']) > 0
            if not ok:
                failed += 1
            if args.stdout:
                sys.stdout.write(listing)
            else:
                vol_root = os.path.join(root_dir, 'extracted', 'vol')
                if path.startswith(vol_root + os.sep):
                    out_rel = os.path.relpath(path, vol_root)
                else:
                    out_rel = os.path.basename(path)
                outp = os.path.join(args.out_dir, out_rel + '.txt')
                os.makedirs(os.path.dirname(outp), exist_ok=True)
                with open(outp, 'w') as f:
                    f.write(listing)
            rows.append((rel, len(parsed['data']), len(parsed['symbols']), frames, insns,
                         len(parsed['gaps']), parsed['overlaps'], 'OK' if ok else 'FAIL'))
            print('%-70s bytes=%6d syms=%4d frames=%4d insns=%5d gaps=%d overlaps=%d %s' % (
                rel, len(parsed['data']), len(parsed['symbols']), frames, insns,
                len(parsed['gaps']), parsed['overlaps'], 'OK' if ok else 'FAIL'))
        except Exception as exc:
            failed += 1
            rel = os.path.relpath(path, root_dir)
            print('%-70s ERROR: %s' % (rel, exc))
            rows.append((rel, os.path.getsize(path), 0, 0, 0, 1, 0, 'FAIL'))

    if not args.stdout and args.audit:
        os.makedirs(os.path.dirname(os.path.abspath(args.audit)), exist_ok=True)
        with open(args.audit, 'w') as f:
            f.write('file\tbytes\tsymbols\tframes\tinstructions\tgaps\toverlaps\tstatus\n')
            for row in rows:
                f.write('%s\t%d\t%d\t%d\t%d\t%d\t%d\t%s\n' % row)
    print('files=%d ok=%d fail=%d' % (len(files), len([r for r in rows if r[7] == 'OK']), failed))
    return 0 if failed == 0 else 1

if __name__ == '__main__':
    sys.exit(main())
