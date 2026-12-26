#!/usr/bin/env python3
"""Give every caller view of a float-argument callee its canonical prototype.

EBOOT 0x283eec (gt_value_new_float_bits), 0x3885ac and 0x29ec90 take a slot pointer in a0 and a
float in $f12. Most generated folder views spell them `(u32 value, void *object2)`, the float's bits
in front of the pointer: psp-gcc then passes the bits in a0 and the slot in a1, so the callee writes
through the bits and reads a stale $f12, and x86-64 truncates the slot. Views spelled
`(float fvalue, void *object2)` pass the right registers on both targets but not in the definition's
order, which the native prototype gate flags.

Every view becomes the canonical `(void *slot, float value)` (return type: void, or void * for the
two that return their slot) and each call site swaps its arguments. A float argument that was a u32
becomes a float by what it holds, checked against the EBOOT caller (the instructions that set the
float register before the `jal`):

  integer literal                 exact float literal (1.0f) or GenBitsF32(literal)
  gt_fpu_bits(x)                  x
  memory/GPR bits                 GenBitsF32(expr)   (a field, a local loaded from memory, ...)
  a call's $f0 (mov.s $f12,$f0)   the local becomes float and the producing call returns float: its
                                  function-pointer typedef, or its extern view, when no other file
                                  of the folder uses it. A direct producer whose arguments all arrive
                                  in $f12.. (EBOOT argmask) takes float parameters, converted by the
                                  same rules.

Other reads and stores of a retyped local keep integer context (gt_fpu_bits(v) / v = GenBitsF32(e)),
and other calls of a retyped producer are read as gt_fpu_bits(call): the rest of the function
computes what it computed before. Sites these rules cannot settle (a view missing the float argument,
an EBOOT/rewrite call-count mismatch, a producer shared with other files) are reported, and the
files calling that view are left unchanged.

Usage: python3 -m tools.gen.float_args [--apply] [--folders a,b] [--report path.json]
"""
import argparse
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from fractions import Fraction

from . import inputs as inp

ROOT = inp.ROOT
PSPGCC = os.environ.get('PSPGCC', os.path.expanduser('~/pspdev/bin/psp-gcc'))
OBJDUMP = PSPGCC[:-3] + 'objdump'
TARGETS = (0x283eec, 0x3885ac, 0x29ec90)
FPU_INCLUDE = '#include "../include/gt_fpu.h"\n'
INT_TYPES = r'(?:u8|s8|u16|s16|u32|s32|int|unsigned int|unsigned)'
LITERAL = re.compile(r'\(?\s*(0[xX][0-9a-fA-F]+|\d+)[uU]?\s*\)?')
DEF_RE = re.compile(r'^([A-Za-z_][\w \t\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*\{', re.M)
VIEW_RE = (r'^(?P<pre>[ \t]*(?:extern[ \t]+)?)(?P<ret>[A-Za-z_][\w \t]*?[\s\*]+)(?P<sym>%s)'
           r'\s*\((?P<params>[^;{}()]*)\)(?P<post>\s*;)')


class Unsettled(Exception):
    pass


# ---------------------------------------------------------------- C text helpers
def comment_spans(text):
    return [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/|//[^\n]*', text, re.S)]


def in_spans(pos, spans):
    return any(a <= pos < b for a, b in spans)


def matching(text, i, open_ch='(', close_ch=')'):
    depth = 0
    for k in range(i, len(text)):
        if text[k] == open_ch:
            depth += 1
        elif text[k] == close_ch:
            depth -= 1
            if depth == 0:
                return k
    return -1


def split_args(text, lp, rp):
    """[(start, end)] of the top-level arguments between text[lp] == '(' and text[rp] == ')',
    surrounding blanks excluded."""
    out, depth, start = [], 0, lp + 1
    for k in range(lp + 1, rp + 1):
        ch = text[k]
        if k == rp or (ch == ',' and depth == 0):
            a, b = start, k
            while a < b and text[a].isspace():
                a += 1
            while b > a and text[b - 1].isspace():
                b -= 1
            if b > a:
                out.append((a, b))
            start = k + 1
        elif ch in '([{':
            depth += 1
        elif ch in ')]}':
            depth -= 1
    return out


def split_params(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return [p for p in out if p != 'void']


def param_class(p):
    if '*' in p or 'GT_PTR32' in p:
        return 'ptr'
    if re.match(r'(?:const\s+)?(?:float|f32)\b', p):
        return 'float'
    return 'int'


def param_name(p, i):
    m = re.search(r'([A-Za-z_]\w*)\s*$', p)
    return m.group(1) if m and m.group(1) not in ('u32', 's32', 'float', 'int', 'void') else 'arg%d' % i


def is_declaration(text, start):
    """True when the call-looking `sym(` at start is a declaration or definition."""
    k = start
    while k > 0 and text[k - 1] not in ';{}\n#':
        k -= 1
    prefix = text[k:start].strip()
    if not prefix or re.search(r'[=(,?:!<>+\-/%&|^]|\breturn\b', prefix):
        return False
    return re.fullmatch(r'(?:(?:extern|static|__inline__|inline|const)\s+)*[A-Za-z_]\w*(?:\s+\w+)*[\s*]*',
                        prefix) is not None


def find_calls(text, sym, comments=None):
    """[(start, lparen, rparen)] of the calls of sym; comments and declarations excluded."""
    cs = comment_spans(text) if comments is None else comments
    out = []
    for m in re.finditer(r'(?<![\w.>])' + re.escape(sym) + r'\s*\(', text):
        if in_spans(m.start(), cs) or is_declaration(text, m.start()):
            continue
        lp = m.end() - 1
        rp = matching(text, lp)
        if rp > 0:
            out.append((m.start(), lp, rp))
    return out


def expr_end(text, i):
    depth = 0
    for k in range(i, len(text)):
        ch = text[k]
        if ch in '([{':
            depth += 1
        elif ch in ')]}':
            if depth == 0:
                return k
            depth -= 1
        elif ch in ';,' and depth == 0:
            return k
    return len(text)


def is_statement(text, start, end):
    """True when text[start:end] is a whole expression statement (its value unused)."""
    k = start - 1
    while k >= 0 and text[k].isspace():
        k -= 1
    j = end
    while j < len(text) and text[j].isspace():
        j += 1
    return (k < 0 or text[k] in ';{}') and j < len(text) and text[j] == ';'


def float_literal(bits):
    """An exact C float literal for the bit pattern, or None."""
    if bits == 0:
        return '0.0f'
    if ((bits >> 23) & 0xff) in (0, 0xff):
        return None
    f = struct.unpack('<f', struct.pack('<I', bits))[0]
    s = repr(f)
    if 'e' in s or Fraction(s) != Fraction(f):
        return None
    return s + 'f'


def call_kind(rhs):
    """For an expression that is one call: ('cast', typedef) for ((T) p)(...), ('member', name) for
    x->name(...), ('direct', sym) for sym_<addr>(...); else None. Leading casts are not calls."""
    r = rhs.strip()
    if not r.endswith(')'):
        return None
    depth = 0
    for k in range(len(r) - 1, -1, -1):
        if r[k] == ')':
            depth += 1
        elif r[k] == '(':
            depth -= 1
            if depth == 0:
                callee = r[:k].strip()
                break
    else:
        return None
    m = re.fullmatch(r'\(\s*\(\s*([A-Za-z_]\w*)\s*\)\s*[\w.\->\[\]]+\s*\)', callee)
    if m:
        return ('cast', m.group(1))
    m = re.fullmatch(r'[\w.\[\]]+(?:\[[^\]]*\])*(?:\s*->\s*\w+)*\s*->\s*([A-Za-z_]\w*)', callee)
    if m:
        return ('member', m.group(1))
    m = re.fullmatch(r'([A-Za-z_]\w*_([0-9a-fA-F]{8}))', callee)
    if m:
        return ('direct', m.group(1))
    return None


# ---------------------------------------------------------------- EBOOT side
class Eboot:
    CALLS = ('jal', 'jalr', 'bal', 'bgezal', 'bltzal')
    SAVED_F = {'f%d' % i for i in range(20, 32)}

    def __init__(self, inputs):
        from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
        self.inputs = inputs
        self.md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
        self.md.skipdata = True
        self._cache = {}

    def insns(self, addr):
        if addr not in self._cache:
            size = (self.inputs.funcs.get(addr) or {}).get('size') or self.inputs.func_size_from_elf(addr)
            code = self.inputs.code_bytes(addr, int(size)) or b''
            ins = []
            for i in self.md.disasm(code, addr):
                ops = [o.strip().replace('$', '') for o in i.op_str.split(',')] if i.op_str.strip() else []
                ins.append((i.address, i.mnemonic, ops))
            targets = set()
            for a, mn, ops in ins:
                if (mn.startswith('b') or mn == 'j') and ops:
                    try:
                        targets.add(int(ops[-1], 16))
                    except ValueError:
                        pass
            self._cache[addr] = (ins, targets)
        return self._cache[addr]

    def jal_sites(self, addr, target):
        ins, _ = self.insns(addr)
        return [k for k, (a, mn, ops) in enumerate(ins) if mn == 'jal' and ops and int(ops[0], 16) == target]

    @staticmethod
    def _writes(mn, ops, reg):
        if mn in ('mfc1', 'cfc1') and ops:
            return not reg.startswith('f') and ops[0] == reg     # GPR destination
        if not ops or mn in ('swc1', 'sw', 'sb', 'sh', 'ctc1') or mn.startswith('c.'):
            return False
        if mn == 'mtc1':
            return len(ops) > 1 and ops[1] == reg
        if mn.startswith('b') or mn in ('j', 'jr', 'jal', 'jalr'):
            return False
        return ops[0] == reg

    def f_origin(self, addr, k, reg='f12'):
        """How `reg` got its value at the call ins[k], scanning back from the delay slot inside the
        basic block: ('callret', index) when it is an earlier call's $f0 (moved over, maybe through
        saved FPU registers); (mnemonic, index) of the instruction that wrote it; ('param', None)
        when nothing before it in the function did; ('unknown', None) at a join or another call."""
        ins, targets = self.insns(addr)
        seq = ([k + 1] if k + 1 < len(ins) else []) + list(range(k - 1, -1, -1))
        cur = reg
        for pos, j in enumerate(seq):
            a, mn, ops = ins[j]
            if mn.startswith('.'):
                return ('unknown', None)     # capstone skipped it (Allegrex VFPU: mfv/vmfvc can write a GPR)
            if pos > 0 and mn in self.CALLS:
                if cur == 'f0':
                    return ('callret', j)
                if cur in self.SAVED_F:
                    continue
                return ('unknown', None)
            if self._writes(mn, ops, cur):
                if mn == 'mov.s' and len(ops) > 1:
                    cur = ops[1]
                    continue
                return (mn, j)
            if pos > 0 and a in targets and j > 0:
                return ('unknown', None)     # a join: another path reaches here
        return ('param', None)


# ---------------------------------------------------------------- canonical side
def canonical_rows():
    rows = {}
    for line in open(os.path.join(ROOT, 'config', 'link_manifest.tsv')):
        if line.startswith('#'):
            continue
        p = line.rstrip('\n').split('\t')
        if len(p) > 1 and p[1].startswith('rewrite/'):
            rows[int(p[0], 16)] = p[1]
    return rows


def canonical_view(path):
    """(return type, [(class, name)]) of the canonical definition; pointers become void *."""
    text = re.sub(r'/\*.*?\*/', '', open(os.path.join(ROOT, path)).read(), flags=re.S)
    m = DEF_RE.search(text)
    if not m:
        return None
    ret = m.group(1).strip()
    ret = 'void *' if '*' in ret else ret
    params = [(param_class(p), param_name(p, i)) for i, p in enumerate(split_params(m.group(3)))]
    return ret, params


def view_decl(m, sym, canon):
    ret, params = canon
    if re.sub(r'\s', '', m.group('ret')) == 'void':
        ret = 'void'                                     # the caller ignores the result: keep it so
    head = ret if ret.endswith('*') else ret + ' '
    return '%s%s%s(%s)%s' % (m.group('pre'), head, sym,
                             ', '.join(('void *' if c == 'ptr' else 'float ') + n for c, n in params),
                             m.group('post'))


def plan_view(m, canon):
    """('same'|'ok'|'manual', old index -> new index, old classes) for one view declaration."""
    ret, params = canon
    old = split_params(m.group('params'))
    ocls = [param_class(p) for p in old]
    want = [c for c, _ in params]
    rcls = 'ptr' if '*' in m.group('ret') else re.sub(r'\s', '', m.group('ret'))
    if ocls == want and rcls in ('void', 'ptr' if '*' in ret else re.sub(r'\s', '', ret)):
        return 'same', list(range(len(old))), ocls     # a void view of a value-returning callee is fine
    if len(old) != len(want) or ocls.count('ptr') != want.count('ptr'):
        return 'manual', None, ocls
    slots = {'ptr': [j for j, w in enumerate(want) if w == 'ptr'],
             'float': [j for j, w in enumerate(want) if w == 'float']}
    mapping = []
    for c in ocls:
        q = slots['ptr' if c == 'ptr' else 'float']
        if not q:
            return 'manual', None, ocls
        mapping.append(q.pop(0))
    return 'ok', mapping, ocls


# ---------------------------------------------------------------- one .c file
class FileJob:
    """Edits of one .c file, as (start, end, text) spans on its original text."""

    def __init__(self, folder, path):
        self.fo = folder
        self.path = path
        self.text = folder.text(path)
        self.comments = comment_spans(self.text)
        m = re.search(r'EBOOT\s+(?:0x)?([0-9a-fA-F]{8})', self.text[:400])
        self.addr = int(m.group(1), 16) if m else None
        dm = DEF_RE.search(self.text)
        if not dm:
            raise Unsettled('no function definition')
        self.body = (dm.end() - 1, matching(self.text, dm.end() - 1, '{', '}'))
        self.edits = []            # (start, end, new)
        self.claimed = []          # spans whose identifiers were already decided
        self.float_locals = {}     # name -> starts of the producer assignments kept as float stores
        self.retyped_calls = {}    # ('direct'|'cast'|'member', name) -> [(start, end)] producer calls read as float
        self.hdr_edits = []        # (header, old, new)
        self.notes = []
        self.changed_semantics = False

    def edit(self, a, b, new):
        for (x, y, _) in self.edits:
            if a < y and x < b:
                raise Unsettled('overlapping edits at line %d' % (self.text.count('\n', 0, a) + 1))
        self.edits.append((a, b, new))
        self.claimed.append((a, b))

    def line(self, pos):
        return self.text.count('\n', 0, pos) + 1

    def eboot_sites(self, target, nsites):
        if self.addr is None:
            return [None] * nsites
        ks = self.fo.eboot.jal_sites(self.addr, target)
        return ks

    def origin(self, ks, n, nsites, freg):
        if not ks:
            return ('unknown', None)
        if len(ks) == nsites:
            return self.fo.eboot.f_origin(self.addr, ks[n], freg)
        orgs = {self.fo.eboot.f_origin(self.addr, k, freg)[0] for k in ks}
        return (orgs.pop(), None) if len(orgs) == 1 else ('unknown', None)

    def local_decl(self, var):
        lb, rb = self.body
        m = re.search(r'^([ \t]*)(%s)([ \t]+%s)([ \t]*=[ \t]*([^;,]+))?[ \t]*;' % (INT_TYPES, re.escape(var)),
                      self.text[lb:rb], re.M)
        if not m:
            return None
        return lb + m.start(), lb + m.end(), m

    def assignments(self, var):
        """[(lhs_start, rhs_start, rhs_end)] of `var = rhs` in the body (declarations excluded)."""
        lb, rb = self.body
        out = []
        for m in re.finditer(r'(?<![\w.>])' + re.escape(var) + r'\s*=(?!=)', self.text[lb:rb]):
            s = lb + m.start()
            if in_spans(s, self.comments):
                continue
            ls = self.text.rfind('\n', 0, s) + 1
            if re.match(r'[ \t]*%s[ \t]+$' % INT_TYPES, self.text[ls:s]):
                continue
            rs = lb + m.end()
            out.append((s, rs, expr_end(self.text, rs)))
        return out

    def blocks(self):
        """[(open, close)] of the brace blocks of the function body."""
        if not hasattr(self, '_blocks'):
            lb, rb = self.body
            out, stack = [], []
            for k in range(lb, rb + 1):
                if in_spans(k, self.comments):
                    continue
                if self.text[k] == '{':
                    stack.append(k)
                elif self.text[k] == '}' and stack:
                    out.append((stack.pop(), k))
            self._blocks = out
        return self._blocks

    def innermost(self, pos):
        inner = [b for b in self.blocks() if b[0] < pos < b[1]]
        return min(inner, key=lambda b: b[1] - b[0]) if inner else self.body

    def reaching(self, var, site):
        """Assignments of var that can reach `site` in structured code: those before it that no later
        assignment on every path kills (one at the top level of a block enclosing the site), plus,
        when the site is in a loop, those later in the loop body."""
        asg = self.assignments(var)
        out = []
        for x in asg:
            if x[0] < site:
                killed = any(x[0] < y[0] < site and self.innermost(y[0])[0] < site < self.innermost(y[0])[1]
                             for y in asg)
                if not killed:
                    out.append(x)
        for (o, c) in self.blocks():
            if o < site < c and re.search(r'\b(?:while|for|do)\b[^;{}]*$', self.text[max(0, o - 120):o]):
                out.extend(x for x in asg if site < x[0] < c and x not in out)
        return out

    # -- the float value of an expression that holds a float's bits ----------
    def float_expr(self, a, b, org, why):
        """Replacement text for text[a:b] read as a float (it held the float's bits as u32)."""
        expr = self.text[a:b]
        fb = self.fo.from_bits
        m = LITERAL.fullmatch(expr)
        if m:
            bits = int(m.group(1), 0) & 0xffffffff
            return float_literal(bits) or '%s(0x%08xU)' % (fb, bits)
        m = re.fullmatch(r'gt_fpu_bits\s*\((.*)\)', expr, re.S)
        if m and matching(expr, expr.index('(')) == len(expr) - 1:
            self.changed_semantics = True
            return m.group(1).strip()
        if re.fullmatch(r'[A-Za-z_]\w*', expr) and re.search(r'\bfloat\s+%s\s*[;,)=]' % re.escape(expr), self.text):
            self.changed_semantics = True
            return expr
        if re.fullmatch(r'[A-Za-z_]\w*', expr) and self.local_decl(expr):
            var = expr
            reach = self.reaching(var, a)
            calls = [x for x in reach if call_kind(self.text[x[1]:x[2]])]
            if not calls:
                return '%s(%s)' % (fb, var)
            if org[0] != 'callret':
                raise Unsettled('%s: %s holds a call result, EBOOT float from %s' % (why, var, org[0]))
            if len(reach) != 1:
                raise Unsettled('%s: %d assignments of %s reach line %d' % (why, len(reach), var, self.line(a)))
            asg = reach[0]
            self.retype_producer(asg[1], asg[2], org, why)
            self.float_locals.setdefault(var, set()).add(asg[0])
            self.changed_semantics = True
            return var
        m = re.fullmatch(r'(Gen(?:Add|Sub|Mul|Div|Neg|Abs|Sqrt|Mov)F|gt_fpu_(?:add|sub|mul|div|neg|abs|sqrt|mov|from_bits)'
                         r'|GenBitsF32)\s*\(.*\)', expr, re.S)
        if m and matching(expr, expr.index('(')) == len(expr) - 1:
            self.changed_semantics = True
            return expr                                  # already a float (the old view converted it)
        m = re.fullmatch(r'R8U_[PA]\s*\((.*)\)', expr, re.S)
        if m and matching(expr, expr.index('(')) == len(expr) - 1 and not re.search(r'\w\s*\(', m.group(1)):
            return '%s(%s)' % (fb, m.group(1).strip())
        if call_kind(expr) or re.search(r'[A-Za-z_]\w*\s*\(', re.sub(r'gt_fpu_bits\s*\(|GenBitsF32\s*\(', '', expr)):
            raise Unsettled('%s: float argument `%s` contains a call' % (why, expr))
        return '%s(%s)' % (fb, expr)

    # -- a call whose $f0 result is the float -------------------------------
    def retype_producer(self, a, b, org, why):
        kind = call_kind(self.text[a:b])
        if kind is None:
            raise Unsettled('%s: producer `%s` is not one call' % (why, self.text[a:b].strip()))
        fo = self.fo
        done = kind in self.retyped_calls
        self.retyped_calls.setdefault(kind, []).append((a, b))
        if done:
            return
        if kind[0] in ('cast', 'member'):
            if kind[0] == 'cast':
                tname = kind[1]
            else:
                a8 = '%08x' % self.addr
                cands = set()
                for t in fo.headers.values():
                    for m in re.finditer(r'\b([A-Za-z_]\w*_%s(?:_\w+)?)\s+%s\s*;' % (a8, re.escape(kind[1])), t):
                        cands.add(m.group(1))
                if len(cands) != 1:
                    raise Unsettled('%s: function-pointer type of member %s (%s)' % (why, kind[1], sorted(cands)))
                tname = cands.pop()
            if fo.uses_elsewhere(tname, self.path):
                raise Unsettled('%s: typedef %s is used by other files' % (why, tname))
            for h, t in fo.headers.items():
                m = re.search(r'^([ \t]*typedef[ \t]+)([A-Za-z_][\w \t\*]*?)([ \t]*\([ \t]*\*[ \t]*%s[ \t]*\)[ \t]*\([^;]*\)[ \t]*;)'
                              % re.escape(tname), t, re.M)
                if m:
                    if m.group(2).strip() == 'float':
                        return
                    if '*' in m.group(2):
                        raise Unsettled('%s: typedef %s returns a pointer' % (why, tname))
                    self.hdr_edits.append((h, m.group(0), m.group(1) + 'float' + m.group(3)))
                    self.notes.append('typedef %s returns float' % tname)
                    return
            raise Unsettled('%s: typedef %s not found' % (why, tname))
        sym = kind[1]
        addr = int(sym[-8:], 16)
        local = re.search(r'^([ \t]*(?:extern[ \t]+)?)(%s|float)([ \t]+%s[ \t]*\()([^;{}()]*)(\)[ \t]*;)'
                          % (INT_TYPES, re.escape(sym)), self.text, re.M)
        where = None
        if local and not in_spans(local.start(), self.comments):
            where, m = self.path, local
        else:
            for h, t in fo.headers.items():
                m = re.search(r'^([ \t]*(?:extern[ \t]+)?)(%s|float)([ \t]+%s[ \t]*\()([^;{}()]*)(\)[ \t]*;)'
                              % (INT_TYPES, re.escape(sym)), t, re.M)
                if m:
                    where = h
                    break
        if where is None:
            raise Unsettled('%s: view of producer %s not found' % (why, sym))
        if where != self.path and fo.uses_elsewhere(sym, self.path):
            raise Unsettled('%s: view %s is used by other files' % (why, sym))
        params = split_params(m.group(4))
        new_params = m.group(4)
        am = fo.eboot.inputs.argmask_for(addr)
        fbits = ((am or 0) >> 8) & 0xff if am not in (None, 0xffff) else 0
        if fbits:
            if am & 0xff or len(params) != bin(fbits).count('1') or any(param_class(p) == 'ptr' for p in params):
                raise Unsettled('%s: producer %s takes floats (argmask %04x), view (%s)' % (why, sym, am, m.group(4)))
            new_params = ', '.join(p if param_class(p) == 'float' else 'float ' + param_name(p, i)
                                   for i, p in enumerate(params))
            if new_params != m.group(4):
                self.convert_producer_args(sym, addr, [i for i, p in enumerate(params) if param_class(p) == 'int'])
        new = m.group(1) + 'float' + m.group(3) + new_params + m.group(5)
        if new != m.group(0):
            if where == self.path:
                self.edit(local.start(), local.end(), new)
            else:
                self.hdr_edits.append((where, m.group(0), new))
            self.notes.append('view %s' % new.strip())

    def convert_producer_args(self, sym, addr, int_idx):
        sites = find_calls(self.text, sym, self.comments)
        ks = self.eboot_sites(addr, len(sites))
        if len(ks) != len(sites):
            raise Unsettled('%s: %d EBOOT calls, %d rewrite calls' % (sym, len(ks), len(sites)))
        for n, (start, lp, rp) in enumerate(sites):
            args = split_args(self.text, lp, rp)
            for fi, i in enumerate(int_idx):
                a, b = args[i]
                org = self.origin(ks, n, len(sites), 'f%d' % (12 + fi))
                new = self.float_expr(a, b, org, sym)
                if new != self.text[a:b]:
                    self.edit(a, b, new)
                else:
                    self.claimed.append((a, b))

    # -- finishing: locals and other calls of retyped producers keep integer context
    def finish(self):
        fb = self.fo.from_bits
        lb, rb = self.body
        for var, keep in self.float_locals.items():
            d = self.local_decl(var)
            if d is None:
                raise Unsettled('declaration of %s' % var)
            s, e, m = d
            init = ''
            if m.group(4):
                lm = LITERAL.fullmatch(m.group(5).strip())
                if not lm:
                    raise Unsettled('initialiser of %s' % var)
                bits = int(lm.group(1), 0) & 0xffffffff
                init = ' = ' + (float_literal(bits) or '%s(0x%08xU)' % (fb, bits))
            self.edit(s, e, m.group(1) + 'float' + m.group(3) + init + ';')
            asg = {x[0]: x for x in self.assignments(var)}
            for occ in re.finditer(r'(?<![\w.>])' + re.escape(var) + r'\b', self.text[lb:rb]):
                p = lb + occ.start()
                q = lb + occ.end()
                if in_spans(p, self.comments) or in_spans(p, self.claimed):
                    continue
                if p in asg:
                    _, rs, re_ = asg[p]
                    if p in keep:
                        continue
                    self.edit(rs, re_, ' %s(%s)' % (fb, self.text[rs:re_].strip()))
                    continue
                after = self.text[q:q + 3]
                before = self.text[max(lb, p - 2):p]
                if re.match(r'\s*(?:[-+*/%&|^]|<<|>>)=', after) or re.match(r'\s*(?:\+\+|--)', after) \
                        or re.search(r'(?:\+\+|--)\s*$', before) or re.search(r'(?<!&)&\s*$', before):
                    raise Unsettled('%s: compound use or address taken at line %d' % (var, self.line(p)))
                self.edit(p, q, 'gt_fpu_bits(%s)' % var)
        for kind, keep in self.retyped_calls.items():
            if kind[0] == 'cast':
                pat = r'\(\s*\(\s*%s\s*\)\s*[\w.\->\[\]]+\s*\)\s*\(' % re.escape(kind[1])
            elif kind[0] == 'member':
                pat = r'->\s*%s\s*\(' % re.escape(kind[1])
            else:
                pat = r'(?<![\w.>])%s\s*\(' % re.escape(kind[1])
            for m in re.finditer(pat, self.text[lb:rb]):
                p = lb + m.start()
                if in_spans(p, self.comments):
                    continue
                lp = lb + m.end() - 1
                rp = matching(self.text, lp)
                # the whole call expression: back to the start of the callee operand
                s = p
                if kind[0] == 'member':
                    s = p
                    while s > lb and (self.text[s - 1].isalnum() or self.text[s - 1] in '_.[]->' or
                                      (self.text[s - 1] == ']')):
                        s -= 1
                if any(x <= s < y for x, y in keep):
                    continue
                if in_spans(s, self.claimed) or is_statement(self.text, s, rp + 1):
                    continue
                self.edit(s, rp + 1, 'gt_fpu_bits(%s)' % self.text[s:rp + 1])

    def result(self):
        t = self.text
        for a, b, new in sorted(self.edits, reverse=True):
            t = t[:a] + new + t[b:]
        return t


# ---------------------------------------------------------------- one folder
class Folder:
    def __init__(self, name, eboot, canon):
        self.name = name
        self.dir = os.path.join(ROOT, 'rewrite', name)
        self.eboot = eboot
        self.canon = canon
        self.headers = {h: open(h).read() for h in sorted(glob.glob(os.path.join(self.dir, '*.h')))}
        self.cfiles = sorted(glob.glob(os.path.join(self.dir, '*.c')))
        self._texts = {}
        allh = '\n'.join(self.headers.values())
        self.from_bits = 'GenBitsF32' if re.search(r'define\s+GenBitsF32\b|\bfloat\s+GenBitsF32\s*\(', allh) \
            else 'gt_fpu_from_bits'
        self.has_fpu = 'gt_fpu.h' in allh
        self.alt = '|'.join(r'[A-Za-z_]\w*_%08x' % a for a in canon)

    def text(self, path):
        if path not in self._texts:
            self._texts[path] = open(path, errors='ignore').read()
        return self._texts[path]

    def uses_elsewhere(self, ident, path):
        pat = re.compile(r'\b' + re.escape(ident) + r'\b')
        return [c for c in self.cfiles if c != path and pat.search(self.text(c))]

    def views_in(self, text):
        cs = comment_spans(text)
        return {m.group('sym'): m for m in re.finditer(VIEW_RE % self.alt, text, re.M)
                if not in_spans(m.start('sym'), cs)}


def convert_file(fo, path, hviews, lviews):
    """FileJob with every target call converted, or raises Unsettled."""
    job = FileJob(fo, path)
    text = job.text
    for sym, m in lviews.items():
        st, mp, oc = plan_view(m, fo.canon[int(sym[-8:], 16)])
        if st == 'manual':
            raise Unsettled('view %s(%s) needs a hand fix' % (sym, m.group('params')))
        if st == 'ok':
            job.edit(m.start(), m.end(), view_decl(m, sym, fo.canon[int(sym[-8:], 16)]))
    for sym in sorted(set(hviews) | set(lviews)):
        m = lviews.get(sym) or hviews[sym][0]
        addr = int(sym[-8:], 16)
        st, mapping, ocls = plan_view(m, fo.canon[addr])
        sites = find_calls(text, sym, job.comments)
        if not sites or st == 'same':
            continue
        if st == 'manual':
            raise Unsettled('view %s(%s) needs a hand fix' % (sym, m.group('params')))
        ks = job.eboot_sites(addr, len(sites))
        for n, (start, lp, rp) in enumerate(sites):
            args = split_args(text, lp, rp)
            if len(args) != len(mapping):
                raise Unsettled('%s call with %d arguments at line %d' % (sym, len(args), job.line(start)))
            vals = []
            nf = 0
            for i, (a, b) in enumerate(args):
                if ocls[i] == 'int':
                    org = job.origin(ks, n, len(sites), 'f%d' % (12 + nf))
                    vals.append((mapping[i], job.float_expr(a, b, org, sym)))
                else:
                    vals.append((mapping[i], text[a:b]))
                if ocls[i] != 'ptr':
                    nf += 1
                job.claimed.append((a, b))
            job.edit(lp + 1, rp, ', '.join(v for _, v in sorted(vals)))
            if 'int' in ocls:
                job.changed_semantics = True
    job.finish()
    return job


def process_folder(name, eboot, canon, sib):
    fo = Folder(name, eboot, canon)
    hviews = {}
    for h, t in fo.headers.items():
        for sym, m in fo.views_in(t).items():
            hviews[sym] = (m, h)
    callers = []
    for c in fo.cfiles:
        t = fo.text(c)
        lv = fo.views_in(t)
        if lv or any(sym in t and find_calls(t, sym) for sym in hviews):
            callers.append((c, lv))
    if not callers and not any(plan_view(m, canon[int(s[-8:], 16)])[0] == 'ok' for s, (m, h) in hviews.items()):
        return None
    rep = {'folder': name, 'views': [], 'files': [], 'manual': []}
    jobs, blocked = {}, set()
    for c, lv in callers:
        rel = os.path.relpath(c, ROOT)
        try:
            job = convert_file(fo, c, hviews, lv)
            jobs[c] = job
            rep['files'].append({'file': rel, 'status': 'converted', 'notes': job.notes,
                                 'semantics': job.changed_semantics})
        except Unsettled as e:
            rep['files'].append({'file': rel, 'status': 'manual', 'why': str(e)})
            rep['manual'].append('%s: %s' % (rel, e))
            t = fo.text(c)
            blocked.update(s for s in hviews if s in t and find_calls(t, s))
    new_headers = dict(fo.headers)
    for sym, (m, h) in hviews.items():
        st = plan_view(m, canon[int(sym[-8:], 16)])[0]
        rep['views'].append({'header': os.path.relpath(h, ROOT), 'symbol': sym, 'old': m.group(0).strip(),
                             'status': 'kept' if sym in blocked and st == 'ok' else st})
    # a file whose header view stays (another caller needs a hand fix) must stay as well
    for c in list(jobs):
        t = fo.text(c)
        if any(s in t and find_calls(t, s) for s in blocked):
            del jobs[c]
            for f in rep['files']:
                if f['file'] == os.path.relpath(c, ROOT):
                    f['status'] = 'held'
    for sym, (m, h) in hviews.items():
        if sym in blocked or plan_view(m, canon[int(sym[-8:], 16)])[0] != 'ok':
            continue
        t = new_headers[h]
        mm = re.search(VIEW_RE % re.escape(sym), t, re.M)
        new_headers[h] = t[:mm.start()] + view_decl(mm, sym, canon[int(sym[-8:], 16)]) + t[mm.end():]
    new_c = {}
    for c, job in jobs.items():
        new_c[c] = job.result()
        for h, old, new in job.hdr_edits:
            if old not in new_headers[h]:
                raise RuntimeError('lost header edit in %s: %s' % (h, old))
            new_headers[h] = new_headers[h].replace(old, new, 1)
    for c, t in new_c.items():
        if fo.has_fpu or not re.search(r'\bgt_fpu_(?:bits|from_bits)\(', t):
            continue
        # the folder header the file includes gets gt_fpu.h after its gt_types.h
        m = re.search(r'^#include "([^"/]+\.h)"', t, re.M)
        main = os.path.join(fo.dir, m.group(1)) if m else None
        ht = new_headers.get(main)
        if ht is None:
            raise RuntimeError('%s: no folder header to include gt_fpu.h from' % c)
        if FPU_INCLUDE in ht:
            continue
        hm = re.search(r'^#include "\.\./include/gt_types\.h"\n', ht, re.M)
        if not hm:
            raise RuntimeError('%s: %s does not include gt_types.h' % (c, main))
        new_headers[main] = ht[:hm.end()] + FPU_INCLUDE + ht[hm.end():]
        rep['include_added'] = os.path.relpath(main, ROOT)
    rep['_headers'] = {h: t for h, t in new_headers.items() if t != fo.headers[h]}
    rep['_cfiles'] = {c: t for c, t in new_c.items() if t != fo.text(c)}
    verify(fo, rep, sib)
    return rep


# ---------------------------------------------------------------- compile checks
def compile_flags(text, sib):
    f = ['-std=gnu89', '-O2', '-G0', '-fno-strict-aliasing']
    if 'gt-stack8:' not in text:
        f.append('-mpreferred-stack-boundary=4')
    m = re.search(r'EBOOT +(?:0x)?([0-9a-fA-F]{8})', text)
    if not (m and int(m.group(1), 16) in sib):
        f.append('-fno-optimize-sibling-calls')
    return f + ['-I' + os.path.join(ROOT, 'rewrite', 'include')]


def objdump(cfile, incdir, flags, out, strict=False):
    extra = ['-Wall', '-Wextra', '-Wstrict-prototypes', '-Wmissing-prototypes', '-Wold-style-definition',
             '-Werror'] if strict else []
    r = subprocess.run([PSPGCC] + flags + extra + ['-I' + incdir, '-c', cfile, '-o', out],
                       capture_output=True, text=True)
    if r.returncode != 0:
        return None, r.stderr
    d = subprocess.run([OBJDUMP, '-d', '-r', out], capture_output=True, text=True).stdout
    return '\n'.join(d.splitlines()[2:]), ''


def verify(fo, rep, sib):
    """Changed files compile with check.sh's psp-gcc warnings; unchanged files compile to the same
    objects with the new headers; files whose edits only swap float arguments stay identical."""
    rep['compile_errors'], rep['unchanged_but_different'], rep['swap_only_but_different'] = [], [], []
    if not rep['_headers'] and not rep['_cfiles']:
        return
    with tempfile.TemporaryDirectory() as td:
        old = os.path.join(td, 'old', fo.name)
        new = os.path.join(td, 'new', fo.name)
        shutil.copytree(fo.dir, old)
        shutil.copytree(fo.dir, new)
        for h, t in rep['_headers'].items():
            open(os.path.join(new, os.path.basename(h)), 'w').write(t)
        for c, t in rep['_cfiles'].items():
            open(os.path.join(new, os.path.basename(c)), 'w').write(t)
        errors, differ, swapped_diff = [], [], []
        semantics = {f['file']: f.get('semantics') for f in rep['files']}
        # identifiers on the changed header lines: only files naming one can compile differently
        idents = set()
        for h, t in rep['_headers'].items():
            oldlines = set(fo.headers[h].splitlines())
            for ln in t.splitlines():
                if ln not in oldlines:
                    idents.update(re.findall(r'[A-Za-z_]\w*', ln))
        idents -= {'extern', 'typedef', 'void', 'float', 'u32', 's32', 'include', 'gt_fpu', 'h', 'include'}
        pat = re.compile(r'\b(?:%s)\b' % '|'.join(re.escape(i) for i in sorted(idents))) if idents else None
        for c in fo.cfiles:
            base = os.path.basename(c)
            flags = compile_flags(fo.text(c), sib)
            if c in rep['_cfiles'] or (pat and pat.search(fo.text(c))):
                strict = c in rep['_cfiles']
                a, _ = objdump(os.path.join(old, base), old, flags, os.path.join(td, 'a.o'))
                b, err = objdump(os.path.join(new, base), new, flags, os.path.join(td, 'b.o'), strict=strict)
                if b is None and strict and objdump(os.path.join(old, base), old, flags, os.path.join(td, 'a.o'),
                                                    strict=True)[0] is None:
                    rep.setdefault('failing_before', []).append(os.path.relpath(c, ROOT))
                    b = objdump(os.path.join(new, base), new, flags, os.path.join(td, 'b.o'))[0]
                if b is None:
                    errors.append('%s: %s' % (os.path.relpath(c, ROOT), err.strip().splitlines()[:3]))
                elif c not in rep['_cfiles'] and a != b:
                    differ.append(os.path.relpath(c, ROOT))
                elif c in rep['_cfiles'] and not semantics.get(os.path.relpath(c, ROOT)) and a != b:
                    swapped_diff.append(os.path.relpath(c, ROOT))
        rep['compile_errors'] = errors
        rep['unchanged_but_different'] = differ
        rep['swap_only_but_different'] = swapped_diff


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--folders')
    ap.add_argument('--report')
    ap.add_argument('--jobs', type=int, default=int(os.environ.get('JOBS', '4')))
    args = ap.parse_args()
    inputs = inp.Inputs()
    eboot = Eboot(inputs)
    rows = canonical_rows()
    canon = {}
    for a in TARGETS:
        v = canonical_view(rows[a]) if a in rows else None
        if not v or [c for c, _ in v[1]] != ['ptr', 'float']:
            sys.exit('canonical 0x%08x (%s) is not (pointer, float): %s' % (a, rows.get(a), v))
        canon[a] = v
    folders = args.folders.split(',') if args.folders else sorted({p.split('/')[1] for p in rows.values()})
    sib = set()
    for line in open(os.path.join(ROOT, 'config', 'sibcall_functions.txt')):
        tok = line.split('#', 1)[0].strip()
        if tok:
            sib.add(int(tok, 16))
    with ThreadPoolExecutor(max_workers=max(1, min(args.jobs, 4))) as ex:
        reps = [r for r in ex.map(lambda f: process_folder(f, eboot, canon, sib), folders) if r]
    applied = 0
    for r in reps:
        bad = r['compile_errors'] or r['unchanged_but_different']
        r['applied'] = bool(args.apply and not bad and (r['_headers'] or r['_cfiles']))
        if r['applied']:
            for p, t in list(r['_headers'].items()) + list(r['_cfiles'].items()):
                open(p, 'w').write(t)
            applied += 1
        r['headers_changed'] = sorted(os.path.relpath(p, ROOT) for p in r.pop('_headers'))
        r['files_changed'] = sorted(os.path.relpath(p, ROOT) for p in r.pop('_cfiles'))
    summ = {'folders': len(reps), 'applied': applied,
            'files_converted': sum(1 for r in reps for f in r['files'] if f['status'] == 'converted'),
            'files_manual': sum(1 for r in reps for f in r['files'] if f['status'] in ('manual', 'held')),
            'compile_errors': sum(len(r['compile_errors']) for r in reps),
            'unchanged_but_different': sum(len(r['unchanged_but_different']) for r in reps),
            'swap_only_but_different': sum(len(r['swap_only_but_different']) for r in reps)}
    if args.report:
        json.dump({'summary': summ, 'folders': reps}, open(args.report, 'w'), indent=1)
    print(json.dumps(summ))
    for r in reps:
        for m in r['manual']:
            print('  manual   ' + m)
        for e in r['compile_errors']:
            print('  error    ' + e)
        for c in r['unchanged_but_different']:
            print('  differs  ' + c)
        for c in r['swap_only_but_different']:
            print('  swapdiff ' + c)


if __name__ == '__main__':
    sys.exit(main())
