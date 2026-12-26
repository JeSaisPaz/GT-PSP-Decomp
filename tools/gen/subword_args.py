#!/usr/bin/env python3
"""Narrow sub-word parameters in the callee, as the EBOOT does.

The EBOOT's compiler narrows a u8/s8/u16/s16 parameter inside the callee (`andi s1,a1,0xff`, `seb`,
`sll/sra`, or a byte store that later loads read back), so its callers pass dirty upper bits.
psp-gcc assumes a sub-word parameter arrives extended and forwards the register unchanged:
0x1647d8 passes 0xfff to 0x161ddc where the original passes 0xff.

For a function whose original narrows the register of a sub-word parameter, the definition takes
the full word and narrows it in its first declaration, with the original's width and signedness
(Ghidra's `char` became s8 even where the original zero-extends):

  void f(Obj *o, s8 flag)            void f(Obj *o, u32 flag_word)
  {                            ->    {
                                       u8 flag = (u8) flag_word;      <- andi a1,a1,0xff

Every declaration of the same name follows the definition. Callers' own extern views (FUN_<addr>)
are left to the prototype unification. A parameter whose unnarrowed register the original uses
(forwards it to a callee that reads that register, compares it, stores the word) is left alone and
reported, as is any function whose arguments do not map to registers simply.

Usage: python3 -m tools.gen.subword_args [--apply] [--band lo:hi] [--folders a,b] [--report path.json]
"""
import argparse
import json
import os
import re
import subprocess
import sys

from . import inputs as inp

ROOT = inp.ROOT
SUBWORD = {'u8': 'u8', 's8': 's8', 'u16': 'u16', 's16': 's16', 'char': 's8', 'signed char': 's8',
           'unsigned char': 'u8', 'short': 's16', 'signed short': 's16', 'unsigned short': 'u16',
           'short int': 's16', 'unsigned short int': 'u16'}
WORD = {'u32', 's32', 'int', 'unsigned', 'unsigned int', 'signed', 'signed int', 'long', 'unsigned long',
        'long int', 'unsigned long int', 'GenCode', 'size_t', 'uintptr_t'}
FLOAT = {'float'}
WIDE_BAIL = {'u64', 's64', 'double', 'long long', 'unsigned long long', 'long double'}
ARG_REGS = 0xff0                                   # $a0-$a3, $t0-$t3 (PSP EABI)
CALLER_SAVED = (0xffff | (1 << 24) | (1 << 25) | (1 << 31)) & ~1


def _bits(*regs):
    m = 0
    for r in regs:
        if r:
            m |= 1 << r
    return m


def decode(w):
    """(read mask, written GPR or None, control) for one Allegrex word.

    control: None, ('br', target, likely), ('j', target), ('jal', target), ('jr', rs), ('jalr', rs)."""
    op, rs, rt, rd, sa, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 0x3f
    imm = w & 0xffff
    simm = imm - 0x10000 if imm & 0x8000 else imm
    if op == 0:
        if fn in (0, 2, 3):
            return _bits(rt), rd, None
        if fn in (4, 6, 7):
            return _bits(rs, rt), rd, None
        if fn == 8:
            return _bits(rs), None, ('jr', rs)
        if fn == 9:
            return _bits(rs), rd, ('jalr', rs)
        if fn in (0x0a, 0x0b):
            return _bits(rs, rt, rd), rd, None      # movz/movn keep rd when the test fails
        if fn in (0x0c, 0x0d, 0x0f):
            return 0, None, None
        if fn in (0x10, 0x12):
            return 0, rd, None
        if fn in (0x11, 0x13):
            return _bits(rs), None, None
        if fn in (0x16, 0x17):
            return _bits(rs), rd, None
        if fn in (0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x2e, 0x2f):
            return _bits(rs, rt), None, None
        return _bits(rs, rt), rd, None
    if op == 1:
        link = rt in (0x10, 0x11, 0x12, 0x13)
        return _bits(rs), 31 if link else None, ('br', simm, rt in (0x02, 0x03, 0x12, 0x13))
    if op in (2, 3):
        return 0, 31 if op == 3 else None, ('jal' if op == 3 else 'j', (w & 0x3ffffff) << 2)
    if op in (4, 5, 0x14, 0x15):
        return _bits(rs, rt), None, ('br', simm, op >= 0x14)
    if op in (6, 7, 0x16, 0x17):
        return _bits(rs), None, ('br', simm, op >= 0x16)
    if 8 <= op <= 0x0e:
        return _bits(rs), rt, None
    if op == 0x0f:
        return 0, rt, None
    if op == 0x10:
        return (0, rt, None) if rs == 0 else ((_bits(rt), None, None) if rs == 4 else (0, None, None))
    if op == 0x11:
        if rs in (0, 2):
            return 0, rt, None
        if rs in (4, 6):
            return _bits(rt), None, None
        if rs == 8:
            return 0, None, ('br', simm, bool(rt & 2))
        return 0, None, None
    if op == 0x12:                                  # VFPU moves and bvf/bvt
        if rs == 3:
            return 0, rt, None
        if rs == 7:
            return _bits(rt), None, None
        if rs == 8:
            return 0, None, ('br', simm, bool(rt & 2))
        return 0, None, None
    if op == 0x1f:
        if fn == 0:
            return _bits(rs), rt, None              # ext
        if fn == 4:
            return _bits(rs, rt), rt, None          # ins
        if fn == 0x20:
            return _bits(rt), rd, None              # seb/seh/wsbh/bitrev
        return 0, None, None
    if 0x20 <= op <= 0x26:
        return _bits(rs, rt if op in (0x22, 0x26) else 0), rt, None
    if op in (0x28, 0x29, 0x2a, 0x2b, 0x2e):
        return _bits(rs, rt), None, None
    if op == 0x30:
        return _bits(rs), rt, None
    if op == 0x38:
        return _bits(rs, rt), rt, None
    if op in (0x2f, 0x31, 0x32, 0x35, 0x36, 0x39, 0x3a, 0x3d, 0x3e):
        return _bits(rs), None, None
    return 0, None, None


def _use(w, r, width, word_at, pc):
    """How instruction `w` uses register `r`, which holds the parameter with dirty bits above `width`.

    Returns (kind, detail):
      'xfer'   the result keeps the parameter's low bits and the dirty bits (move, addiu, xori, or, ...);
      'narrow' a narrowing (detail u8/s8/u16/s16); the result is clean;
      'store'  a byte/halfword store of it (detail 8/16);
      'low'    reads only its low bits (andi 1, ext, sll by >= 32-width); the result is clean;
      'wide'   depends on the dirty bits (compare, right shift, word store, address, ...)."""
    op, rs, rt, rd, sa, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 0x3f
    imm = w & 0xffff
    if op == 0:
        if fn in (0x21, 0x23, 0x24, 0x25, 0x26, 0x27):   # addu subu and or xor nor
            return 'xfer', None
        if fn in (0x0a, 0x0b) and rt != r:                # movz/movn value (not the condition)
            return 'xfer', None
        if fn == 0 and rt == r:                           # sll
            if sa >= 16:
                for j in range(1, 5):                     # the right shift that completes an extension
                    x = word_at(pc + 4 * j)
                    if x is None:
                        break
                    if x >> 26 == 0 and (x & 0x3f) in (2, 3) and (x >> 16) & 31 == rd \
                            and (x >> 6) & 31 == sa and not (x >> 21) & 31:
                        return 'narrow', ('s' if (x & 0x3f) == 3 else 'u') + str(32 - sa)
                    _, wr, ctl = decode(x)
                    if wr == rd or ctl:
                        break
            return ('low', 32 - sa) if sa >= 32 - width else ('xfer', None)
        return 'wide', '%08x' % w
    if op in (0x09, 0x0d, 0x0e):                          # addiu ori xori
        return 'xfer', None
    if op == 0x0c:                                        # andi
        if imm == 0xff:
            return 'narrow', 'u8'
        if imm == 0xffff:
            return 'narrow', 'u16'
        return ('low', width) if imm < (1 << width) else ('xfer', None)
    if op == 0x1f and fn == 0x20 and rt == r and sa in (0x10, 0x18):
        return 'narrow', 's8' if sa == 0x10 else 's16'
    if op == 0x1f and fn == 0:                            # ext rt, rs, pos, size
        top = sa + rd + 1
        return ('low', width) if top <= width else ('wide', 'ext')
    if op == 0x1f and fn == 4:                            # ins rt, rs, pos, size
        if rt == r and rs != r:
            return 'xfer', None
        return ('low', width) if rd - sa + 1 <= width and rt != r else ('wide', 'ins')
    if op in (0x28, 0x29) and rt == r and rs != r:
        bits = 8 if op == 0x28 else 16
        if bits == width:
            return 'store', bits
        return ('low', width) if bits < width else ('wide', 'sh')
    return 'wide', '%08x' % w


class Original:
    """EBOOT code queries for the narrowing analysis."""

    def __init__(self, inputs=None):
        self.inputs = inputs or inp.Inputs()

    def word(self, a):
        return self.inputs.word(a)

    def size(self, addr):
        f = self.inputs.funcs.get(addr) or {}
        return int(f.get('size') or 0)

    def argmask(self, target):
        m = self.inputs.argmask_for(target)
        return 0x0f if m is None else (m & 0xff)       # the runner compares a0-a3 of unknown callees

    def narrowing(self, addr, reg, width):
        """What the original does with incoming GPR `reg` holding a `width`-bit parameter.

        Returns (evidence, why, jalr_regs): evidence 'u8'|'s8'|'u16'|'s16' (narrowed) or 'store8'|'store16'
        (only stored), or None with the reason. jalr_regs: argument registers that still hold the
        parameter at an indirect call (the caller decides from the call's C arguments)."""
        size = self.size(addr)
        if size < 8:
            return None, 'no size', set()
        n = size // 4
        words = [self.word(addr + 4 * i) for i in range(n)]
        if any(x is None for x in words):
            return None, 'no code', set()
        dec = [decode(x) for x in words]
        delay_of = {}
        for i, (_, _, ctl) in enumerate(dec):
            if ctl and i + 1 < n:
                delay_of[i + 1] = i
        state = {0: 1 << reg}
        work = [0]
        narrow, stores, wide, jalr_regs = set(), set(), [], set()

        def word_at(a):
            i = (a - addr) // 4
            return words[i] if 0 <= i < n else None

        def flow(i, s):
            if not (0 <= i < n):
                return
            old = state.get(i, 0)
            if (old | s) != old:
                state[i] = old | s
                work.append(i)

        def call_check(i, s, target, kind):
            if target is None:                       # indirect: only the C call knows its arguments
                jalr_regs.update(r for r in range(4, 12) if (s >> r) & 1)
                return
            hit = s & (self.argmask(target) << 4)
            if hit:
                wide.append('%s@%08x forwards r%d' % (kind, addr + 4 * i, hit.bit_length() - 1))

        while work:
            i = work.pop()
            s = state[i]
            w = words[i]
            reads, wr, ctl = dec[i]
            out = s
            carry = False
            if reads & s:
                for r in range(1, 32):
                    if not (reads >> r) & 1 or not (s >> r) & 1:
                        continue
                    kind, det = _use(w, r, width, word_at, addr + 4 * i)
                    if kind == 'xfer':
                        carry = True
                    elif kind == 'narrow':
                        narrow.add(det)
                    elif kind == 'store':
                        stores.add(det)
                    elif kind == 'wide':
                        wide.append('use@%08x %s' % (addr + 4 * i, det))
            if wr:
                out = (out | (1 << wr)) if carry else (out & ~(1 << wr))
            if ctl:
                if ctl[0] == 'br':
                    if ctl[2]:
                        flow(i + 2, out)                     # likely: the delay slot is skipped when not taken
                    flow(i + 1, out)
                else:
                    flow(i + 1, out)
                continue
            b = delay_of.get(i)
            if b is None:
                flow(i + 1, out)
                continue
            bctl = dec[b][2]
            if bctl[0] == 'br':
                tgt = b + 1 + bctl[1]
                flow(tgt, out)
                if not bctl[2]:
                    flow(i + 1, out)
            elif bctl[0] == 'j':
                t = bctl[1]
                if addr <= t < addr + size:
                    flow((t - addr) // 4, out)
                else:
                    call_check(i, out, t, 'tail')
            elif bctl[0] in ('jal', 'jalr'):
                call_check(i, out, bctl[1] if bctl[0] == 'jal' else None, bctl[0])
                flow(i + 1, out & ~CALLER_SAVED)
            elif bctl[0] == 'jr':
                if bctl[1] == 31:
                    if out & (1 << 2):
                        wide.append('return@%08x' % (addr + 4 * b))
                elif out:
                    wide.append('switch@%08x' % (addr + 4 * b))
        if wide:
            return None, 'wide: ' + ', '.join(sorted(set(wide))[:3]), jalr_regs
        if not narrow:
            if not stores:
                return None, 'not narrowed', jalr_regs
            return 'store%d' % stores.pop(), 'store', jalr_regs
        if len(narrow) > 1:
            return None, 'conflict ' + '+'.join(sorted(narrow)), jalr_regs
        ev = narrow.pop()
        bits = int(ev[1:])
        if bits != width:                                # the original's width wins: re-check under it
            ev2, why2, j2 = self.narrowing(addr, reg, bits)
            if ev2 is None or (ev2 != ev and not ev2.startswith('store')):
                return None, 'width %d vs declared %d: %s' % (bits, width, why2 or ev2), jalr_regs
            return ev, 'narrow', j2
        return ev, 'narrow', jalr_regs


# ----------------------------------------------------------------------------- C text

def _match_paren(s, i):
    """Index just past the ')' that closes the '(' at s[i]."""
    depth = 0
    for k in range(i, len(s)):
        c = s[k]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return k + 1
    return None


def _split_params(p):
    return [p[a:b] for a, b in _param_spans(p)]


def _param_spans(p):
    """(start, end) of each comma-separated parameter of a parameter list, surrounding space excluded."""
    spans, depth, start = [], 0, 0
    for k, c in enumerate(p + ','):
        if c == ',' and depth == 0:
            a, b = start, k
            while a < b and p[a].isspace():
                a += 1
            while b > a and p[b - 1].isspace():
                b -= 1
            spans.append((a, b))
            start = k + 1
            continue
        depth += c == '('
        depth -= c == ')'
    return spans


def _replace_params(text, lp, rp, new):
    """text with the parameters of the list text[lp:rp] ('(' .. ')') replaced by {index: text}."""
    spans = _param_spans(text[lp + 1:rp - 1])
    for i in sorted(new, reverse=True):
        a, b = spans[i]
        text = text[:lp + 1 + a] + new[i] + text[lp + 1 + b:]
    return text


def _param_type_name(prm):
    """('type text', 'name') of a parameter declaration (name '' when unnamed)."""
    prm = re.sub(r'\s+', ' ', prm.strip())
    m = re.match(r'^(?P<t>.*?[\s\*])(?P<n>[A-Za-z_]\w*)$', prm)
    if m and m.group('t').strip() and not re.fullmatch(r'(?:const |volatile |unsigned |signed )*', m.group('t')):
        t = m.group('t').strip()
        if t.replace('const ', '').replace('volatile ', '').strip() not in ('unsigned', 'signed') \
                or m.group('n') in ('int', 'char', 'short', 'long'):
            if m.group('n') not in ('int', 'char', 'short', 'long'):
                return t, m.group('n')
    return prm, ''


def _base_type(t):
    return re.sub(r'\b(?:const|volatile|register)\b', '', t).strip()


def param_regs(params, known_types=()):
    """GPR of each parameter (None for float), or None when the layout is not simple."""
    regs, reg = [], 4
    for prm in params:
        t, _ = _param_type_name(prm)
        bt = re.sub(r'\s+', ' ', _base_type(t))
        if '(' in prm and '*' in prm:
            bt = '*'                                     # function pointer parameter
        if bt in FLOAT:
            regs.append(None)
            continue
        if bt in WIDE_BAIL or '[' in prm or prm == '...':
            return None
        if '*' in bt or bt in SUBWORD or bt in WORD or bt in known_types:
            if reg > 11:
                return None
            regs.append(reg)
            reg += 1
            continue
        return None
    return regs


def find_definition(text, name):
    """(start of the parameter list '(' , index past ')', index of the body '{') or None."""
    for m in re.finditer(r'(?m)^[^\n#;{}]*?\b' + re.escape(name) + r'\s*\(', text):
        lp = m.end() - 1
        rp = _match_paren(text, lp)
        if rp is None:
            continue
        rest = re.match(r'\s*\{', text[rp:])
        if rest and not re.match(r'\s*(?:extern|typedef)\b', text[m.start():m.end()]):
            return lp, rp, rp + rest.end() - 1
    return None


def find_declarations(text, name):
    """[(index of '(', index past ')')] of every prototype of `name` (not definitions, not calls)."""
    out = []
    for m in re.finditer(r'(?m)^[ \t]*(?:extern[ \t]+)?[A-Za-z_][\w \t\*]*?[\s\*]' + re.escape(name) + r'\s*\(', text):
        head = text[m.start():m.end()]
        if re.search(r'\breturn\b|=', head):
            continue
        lp = m.end() - 1
        rp = _match_paren(text, lp)
        if rp is None:
            continue
        if re.match(r'\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?;', text[rp:]):
            out.append((lp, rp))
    return out


def local_type(evidence, declared):
    """C type of the narrowed local for the original's evidence and the declared sub-word type."""
    if evidence.startswith('store'):
        width = int(evidence[5:])
        sign = 's' if SUBWORD[declared].startswith('s') else 'u'
        return '%s%d' % (sign, width)
    return evidence


def narrow_definition(text, name, params_to_narrow):
    """Apply the narrowing to the definition of `name`. params_to_narrow: {index: local type}."""
    d = find_definition(text, name)
    if d is None:
        return None
    lp, rp, lb = d
    params = _split_params(text[lp + 1:rp - 1])
    lines, new = [], {}
    for i, ty in sorted(params_to_narrow.items()):
        t, nm = _param_type_name(params[i])
        if not nm:
            return None
        new[i] = 'u32 %s_word' % nm
        lines.append('%s %s = (%s) %s_word;' % (ty, nm, ty, nm))
    body = text[lb + 1:]
    ind = re.match(r'\n([ \t]+)\S', body)
    ind = ind.group(1) if ind else '  '
    ins = ''.join('\n' + ind + ln for ln in lines)
    text = text[:lb + 1] + ins + text[lb + 1:]
    return _replace_params(text, lp, rp, new)


def narrow_declarations(text, name, indexes):
    """Retype the parameters at `indexes` to u32 in every prototype of `name` in text."""
    decls = find_declarations(text, name)
    if not decls:
        return text, 0
    n = 0
    for lp, rp in reversed(decls):
        params = _split_params(text[lp + 1:rp - 1])
        new = {}
        for i in indexes:
            if i >= len(params):
                break
            t, nm = _param_type_name(params[i])
            if SUBWORD.get(re.sub(r'\s+', ' ', _base_type(t))) is None:
                break
            new[i] = 'u32 %s_word' % nm if nm else 'u32'
        else:
            text = _replace_params(text, lp, rp, new)
            n += 1
    return text, n


# ----------------------------------------------------------------------------- planning

def passes_to_indirect(body, nm):
    """True when `nm` appears in the arguments of a call through a pointer (`o->f(..)`, `(*p)(..)`)."""
    for m in re.finditer(r'(?:->\s*\w+|\.\s*[A-Za-z_]\w*|\))\s*\(', body):
        rp = _match_paren(body, m.end() - 1)
        if rp is None:
            continue
        if any(re.search(r'\b%s\b' % re.escape(nm), a) for a in _split_params(body[m.end():rp - 1])):
            return True
    return False


def plan_function(orig, addr, text, name):
    """{index: (declared, evidence, local type)} to narrow, and {param: reason} skipped."""
    d = find_definition(text, name)
    if d is None:
        return None, {'*': 'no definition'}
    lp, rp, _ = d
    plist = text[lp + 1:rp - 1].strip()
    if plist in ('', 'void'):
        return {}, {}
    params = _split_params(plist)
    sub = [i for i, p in enumerate(params)
           if re.sub(r'\s+', ' ', _base_type(_param_type_name(p)[0])) in SUBWORD]
    if not sub:
        return {}, {}
    known = set(re.findall(r'typedef\s+(?:struct\s+)?\w+\s*\*?\s*(\w+)\s*;', text))
    regs = param_regs(params, known)
    if regs is None:
        return None, {'*': 'argument layout: ' + ', '.join(params)}
    body = text[d[2]:]
    plan, skip = {}, {}
    for i in sub:
        t, nm = _param_type_name(params[i])
        declared = re.sub(r'\s+', ' ', _base_type(t))
        if not nm or not re.search(r'\b%s\b' % re.escape(nm), body):
            skip[nm or str(i)] = 'unused'
            continue
        if re.search(r'\b%s_word\b' % re.escape(nm), text):
            skip[nm] = 'name taken'
            continue
        ev, why, jalr_regs = orig.narrowing(addr, regs[i], int(SUBWORD[declared][1:]))
        if ev is None:
            skip[nm] = why
            continue
        if jalr_regs and passes_to_indirect(body, nm):
            skip[nm] = 'indirect call may read the unnarrowed r%d' % min(jalr_regs)
            continue
        plan[i] = (declared, ev, local_type(ev, declared))
    return plan, skip


def already_narrowed(text, name):
    """{index: local type} of parameters an earlier run narrowed (`u32 x_word` + `T x = (T) x_word;`)."""
    d = find_definition(text, name)
    if d is None:
        return {}
    params = _split_params(text[d[0] + 1:d[1] - 1])
    out = {}
    for i, p in enumerate(params):
        m = re.fullmatch(r'u32\s+(\w+)_word', p.strip())
        if m:
            mm = re.search(r'\{\s*(?:[^;{}]*;\s*)*?(\w+)\s+%s\s*=\s*\(\1\)\s*%s_word\s*;' % (m.group(1), m.group(1)),
                           text[d[2]:d[2] + 2000])
            if mm:
                out[i] = mm.group(1)
    return out


def canonical_rows(lo, hi, folders=None):
    rows = []
    for line in open(os.path.join(ROOT, 'config', 'link_manifest.tsv')):
        if line.startswith('#'):
            continue
        p = line.rstrip('\n').split('\t')
        if len(p) < 2 or not p[1].startswith('rewrite/'):
            continue
        a = int(p[0], 16)
        if not (lo <= a < hi):
            continue
        if folders and p[1].split('/')[1] not in folders:
            continue
        rows.append((a, p[1]))
    return rows


def definition_name(text, addr):
    """Name of the function the file defines for `addr`: the one carrying the address, else the only one."""
    names = []
    for m in re.finditer(r'(?m)^(?!static\b)(?!extern\b)(?!typedef\b)[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\(', text):
        lp = m.end() - 1
        rp = _match_paren(text, lp)
        if rp is not None and re.match(r'\s*\{', text[rp:]):
            names.append(m.group(1))
    tag = '%08x' % addr
    hit = [n for n in names if n.lower().endswith(tag)]
    if len(hit) == 1:
        return hit[0]
    return names[0] if len(names) == 1 else None


def narrow_generated(orig, addr, name, src, proto):
    """Generator hook: the narrowing for one freshly emitted function and its header prototype."""
    try:
        plan, _ = plan_function(orig, addr, src, name)
    except Exception:
        return src, proto
    if not plan:
        return src, proto
    new = narrow_definition(src, name, {i: p[2] for i, p in plan.items()})
    if new is None:
        return src, proto
    proto2, n = narrow_declarations(proto, name, sorted(plan))
    if not n:
        return src, proto
    return new, proto2


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--band', default='0:0x240000', help='ELF VA range lo:hi (default band A)')
    ap.add_argument('--folders')
    ap.add_argument('--addrs', help='file with 0x<addr> per line: only these functions')
    ap.add_argument('--report')
    args = ap.parse_args()
    lo, hi = (int(x, 0) for x in args.band.split(':'))
    folders = set(args.folders.split(',')) if args.folders else None
    only = None
    if args.addrs:
        only = {int(l.split()[0], 16) for l in open(args.addrs) if l.strip() and not l.startswith('#')}
    orig = Original()
    changes, skipped = [], []
    for a, rel in canonical_rows(lo, hi, folders):
        if only is not None and a not in only:
            continue
        path = os.path.join(ROOT, rel)
        try:
            text = open(path).read()
        except OSError:
            continue
        name = definition_name(text, a)
        if not name:
            if re.search(r'\b(?:u8|s8|u16|s16|char|short)\b', text):
                skipped.append({'addr': '0x%08x' % a, 'file': rel, 'why': 'definition not found'})
            continue
        plan, skip = plan_function(orig, a, text, name)
        for nm, why in sorted((skip or {}).items()):
            if why not in ('unused',):
                skipped.append({'addr': '0x%08x' % a, 'file': rel, 'name': name, 'param': nm, 'why': why})
        done = already_narrowed(text, name)
        if done and not plan:                      # an earlier run: its prototypes and views still follow
            changes.append({'addr': '0x%08x' % a, 'file': rel, 'name': name, 'new': None,
                            'params': {str(i): {'local': t} for i, t in sorted(done.items())}})
            continue
        if not plan:
            continue
        new = narrow_definition(text, name, {i: p[2] for i, p in plan.items()})
        if new is None:
            skipped.append({'addr': '0x%08x' % a, 'file': rel, 'name': name, 'why': 'rewrite failed'})
            continue
        changes.append({'addr': '0x%08x' % a, 'file': rel, 'name': name, 'new': new,
                        'params': {str(i): {'declared': p[0], 'evidence': p[1], 'local': p[2]}
                                   for i, p in sorted(plan.items())}})
    # every prototype of a changed name or of its `#define a b` aliases, anywhere in rewrite/
    alias = {}
    r = subprocess.run(['grep', '-rhE', '--include=*.h', r'^\s*#\s*define\s+\w+\s+\w+\s*$',
                        os.path.join(ROOT, 'rewrite')], capture_output=True, text=True)
    for line in r.stdout.splitlines():
        a, b = line.split()[-2:]
        alias.setdefault(a, set()).add(b)
        alias.setdefault(b, set()).add(a)
    by_name = {}
    for c in changes:
        todo, seen = [c['name']], set()
        while todo:
            x = todo.pop()
            if x not in seen:
                seen.add(x)
                todo.extend(alias.get(x, ()))
        for x in seen:
            by_name[x] = c
    # callers' own views of the same address (FUN_<addr>, gen_callee_<sig>_<addr>, ...): the EBOOT's
    # callers pass the word unnarrowed too
    by_addr = {int(c['addr'], 16): c for c in changes}
    if by_addr:
        pat = r'\b[A-Za-z_]\w*_(%s)\s*\(' % '|'.join('%08x' % a for a in sorted(by_addr))
        r = subprocess.run(['grep', '-rhoE', '--include=*.c', '--include=*.h', pat, os.path.join(ROOT, 'rewrite')],
                           capture_output=True, text=True)
        for m in set(r.stdout.split('\n')):
            mm = re.match(r'(\w+)_([0-9a-f]{8})\s*\($', m.strip())
            if mm and m.strip()[:-1].strip() not in by_name:
                by_name[m.strip()[:-1].strip()] = by_addr[int(mm.group(2), 16)]
    decl_files = {}
    names = sorted(by_name)
    if names:
        r = subprocess.run(['grep', '-rlwF', '--include=*.c', '--include=*.h', '-f', '/dev/stdin',
                            os.path.join(ROOT, 'rewrite')], input='\n'.join(names) + '\n',
                           capture_output=True, text=True)
        for f in r.stdout.split():
            decl_files.setdefault(f, set())
    edits = {os.path.join(ROOT, c['file']): c['new'] for c in changes if c['new'] is not None}
    # a folder holding a non-canonical copy of a definition keeps that copy's prototypes
    stale = set()
    for f in sorted(decl_files):
        if f in edits:
            continue
        text = open(f).read()
        for nm in set(re.findall(r'\b\w+\b', text)) & set(by_name):
            if find_definition(text, nm):
                stale.add((os.path.dirname(f), nm))
    decl_count = {}
    for f in sorted(decl_files):
        text = edits.get(f) or open(f).read()
        orig_text = text
        for nm in sorted(set(re.findall(r'\b\w+\b', text)) & set(by_name)):
            if (os.path.dirname(f), nm) in stale:
                continue
            idx = sorted(int(i) for i in by_name[nm]['params'])
            text, n = narrow_declarations(text, nm, idx)
            if n:
                decl_count.setdefault(by_name[nm]['name'], []).append(os.path.relpath(f, ROOT))
        if text != orig_text:
            edits[f] = text
    for c in changes:
        c['declarations'] = decl_count.get(c['name'], [])
        if not c['declarations']:
            c['note'] = 'no prototype found'
    if args.apply:
        for f, text in edits.items():
            open(f, 'w').write(text)
    for c in changes:
        c.pop('new', None)
    summ = {'functions': len(changes), 'parameters': sum(len(c['params']) for c in changes),
            'files_written': len(edits), 'skipped': len(skipped), 'applied': bool(args.apply),
            'folders': sorted({os.path.relpath(f, ROOT).split('/')[1] for f in edits})}
    if args.report:
        json.dump({'summary': summ, 'changes': changes, 'skipped': skipped}, open(args.report, 'w'), indent=1)
    print(json.dumps({k: v for k, v in summ.items() if k != 'folders'}))
    print('folders:', ' '.join(summ['folders']))


if __name__ == '__main__':
    sys.exit(main())
