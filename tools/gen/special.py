"""Special-case translators: true tail calls, PMF dispatch, thunks."""
import re

from . import translate


def decode_delay(word):
    op = word >> 26
    rs = (word >> 21) & 31
    rt = (word >> 16) & 31
    rd = (word >> 11) & 31
    imm = word & 0xffff
    simm = imm - 0x10000 if imm & 0x8000 else imm
    return op, rs, rt, rd, simm, imm


def _word_regs(w):
    """(registers read, register written) by a setup or delay-slot word."""
    op, rs, rt, rd, _, _ = decode_delay(w)
    if op == 0 and (w & 0x3f) in (0x21, 0x25):  # addu / or
        return [r for r in (rs, rt) if r], rd
    if op in (0x09, 0x0d, 0x23):  # addiu, ori, lw
        return ([rs] if rs else []), rt
    if op == 0x0f:  # lui
        return [], rt
    if op in (0x28, 0x29, 0x2b):  # sb, sh, sw
        return [r for r in (rs, rt) if r], None
    return [], None


def tail_thunk(inputs, addr):
    """Detect a true tail-jump entry: up to four register-setup words (li, lui, move, and
    addiu/ori/lw on a lui value), then `j T` with T outside the function.
    Return (target, delay_word, setup_words) or None."""
    setup = []
    lui = set()  # registers holding a lui value, or an address built on one
    while True:
        w = inputs.word(addr + 4 * len(setup))
        if w is None:
            return None
        if (w >> 26) == 2:  # j
            break
        if len(setup) == 4:
            return None
        op, rs, rt, rd, _, _ = decode_delay(w)
        if op in (0x09, 0x0d) and (rs == 0 or rs in lui):  # li, or lui+addiu/ori
            dst, keep = rt, rs != 0
        elif op == 0x0f:  # lui
            dst, keep = rt, True
        elif op == 0x23 and rs in lui:  # lw from a lui address
            dst, keep = rt, False
        elif op == 0 and (w & 0x3f) in (0x21, 0x25) and rt == 0:  # move rd, rs
            dst, keep = rd, rs in lui
        else:
            return None
        lui.discard(dst)
        if keep:
            lui.add(dst)
        setup.append(w)
    d = inputs.word(addr + 4 * len(setup) + 4)
    tgt = (w & 0x3ffffff) << 2
    size = (inputs.funcs.get(addr) or {}).get('size') or 8
    if d is None or addr <= tgt < addr + max(size, 4 * len(setup) + 8):
        return None
    return tgt, d, setup


def _parse_sig_from_path(path):
    fd = translate.parse_any_func(path)
    ft = fd.decl.type
    ret = translate.ctype_text(ft.type) if hasattr(ft, 'type') else 'void'
    params = []
    if hasattr(ft, 'args') and ft.args:
        ps = ft.args.params
        if len(ps) == 1 and translate.ctype_text(ps[0].type) == 'void':
            ps = []
        for p in ps:
            params.append(translate.ctype_text(p.type))
    return ret, params


def _map_type(t):
    t = t.strip()
    if t.endswith('*'):
        return 'void *'
    return translate.TYPE_MAP.get(t, 'u32')


def _name_for(i, ctype):
    if ctype.endswith('*'):
        return 'object' if i == 0 else 'object%d' % (i + 1)
    if ctype == 'float':
        return 'fvalue' if i == 0 else 'fvalue%d' % (i + 1)
    return 'value' if i == 0 else 'value%d' % (i + 1)


def _fmt(ctype, nm):
    if ctype.endswith('*'):
        return ctype[:-1].rstrip() + ' *' + nm
    return ctype + ' ' + nm


def gen_tail(inputs, row, fmeta, addr, target, delay, prefix, header_name, setup=()):
    """Emit a true tail call using the current function's ABI. The setup words before the `j` and
    the delay slot run before the callee: they are folded into its arguments."""
    cur_path = inputs.decomp_file.get(addr)
    if not cur_path:
        raise RuntimeError('tail function has no decomp')
    # Ghidra's view of a setup thunk is the jumped-to body: its ABI comes from the words alone.
    cret, cparams = ('void', []) if setup else _parse_sig_from_path(cur_path)
    tgt_path = inputs.decomp_file.get(target)
    tret, tparams = (_parse_sig_from_path(tgt_path) if tgt_path else ('void', ['u32']))
    # incoming registers -> parameter names for the current function
    in_reg = {}
    params = []
    in_types = []
    i_int = i_flt = 0
    for i, raw in enumerate(cparams):
        base = raw.replace('*', '').strip()
        is_ptr = '*' in raw
        if not is_ptr and base in ('float', 'double'):
            ct = 'float'
            reg = 12 + i_flt
            in_reg[reg] = i
            i_flt += 1
        else:
            ct = 'u32' if is_ptr else _map_type(base)
            reg = 4 + i_int
            in_reg[reg] = i
            i_int += 1
        nm = _name_for(i, ct)
        params.append([ct, nm])
        in_types.append(ct)
    # target argument registers
    tregs = []
    ttypes = []
    i_int = i_flt = 0
    for raw in tparams:
        base = raw.replace('*', '').strip()
        is_ptr = '*' in raw
        if not is_ptr and base in ('float', 'double'):
            tregs.append(12 + i_flt)
            ttypes.append('float')
            i_flt += 1
        else:
            tregs.append(4 + i_int)
            ttypes.append('void *' if is_ptr else _map_type(base))
            i_int += 1
    # Add live incoming argument registers that Ghidra omitted (tail wrappers often
    # pass caller a1/a2 through without declaring them).
    mask = inputs.argmask_for(addr) or 0
    for bit in range(8):
        reg = 4 + bit
        if reg not in in_reg and ((mask >> bit) & 1):
            idx = len(params)
            ct = 'u32'
            nm = _name_for(idx, ct)
            params.append([ct, nm])
            in_reg[reg] = idx
    # Registers the words read before writing them, and target argument registers they never
    # write (passed straight through), are incoming arguments as well.
    words = list(setup) + [delay]
    written = set()
    need = set()
    for w in words:
        srcs, dst = _word_regs(w)
        need.update(r for r in srcs if 4 <= r <= 11 and r not in written)
        if dst:
            written.add(dst)
            if 4 <= dst <= 7:
                # Ghidra's target signature can stop short of a register the words set: the
                # callee still reads it, so the call passes it.
                n_int = sum(1 for r in tregs if 4 <= r <= 7)
                for r in range(4 + n_int, dst + 1):
                    tregs.append(r)
                    ttypes.append('u32')
    need.update(r for r in tregs if r not in written)
    # Arguments are positional within each class (a0.., f12..): no gaps, register order.
    used = set(in_reg) | need
    want = (list(range(4, max([r for r in used if r < 12], default=3) + 1)),
            list(range(12, max([r for r in used if r >= 12], default=11) + 1)))
    have = [[r for r, _ in sorted(((r, i) for r, i in in_reg.items() if r in w), key=lambda x: x[1])]
            for w in want]
    if all(h == w[:len(h)] for h, w in zip(have, want)):
        for r in want[0][len(have[0]):] + want[1][len(have[1]):]:
            ct = 'float' if r >= 12 else 'u32'
            in_reg[r] = len(params)
            params.append([ct, _name_for(len(params), ct)])
    else:  # Ghidra/argmask left them out of order: rebuild in register order
        old = {r: params[i][0] for r, i in in_reg.items()}
        params, in_reg = [], {}
        for r in want[0] + want[1]:
            ct = old.get(r, 'float' if r >= 12 else 'u32')
            in_reg[r] = len(params)
            params.append([ct, _name_for(len(params), ct)])
    ttype_by_reg = dict(zip(tregs, ttypes))
    for reg, idx in list(in_reg.items()):
        tt = ttype_by_reg.get(reg)
        if tt and (tt == 'float' or tt.endswith('*')) and params[idx][0] in ('u32', 's32'):
            params[idx][0] = tt
    # initial value/type per argument register from current params
    regval = {}
    regtype = {}
    for reg, idx in in_reg.items():
        regval[reg] = params[idx][1]
        regtype[reg] = params[idx][0]
    const = {0: 0}   # registers holding a known number
    hi_base = {}     # registers holding a relocated lui: the address base of its HI16/LO16 pair
    addr_of = {}     # registers holding a relocated address (lui+addiu): its ELF VA
    tail_fields = {}
    pre_stmts = []
    sym_externs = []

    pidx = {p[1]: i for i, p in enumerate(params)}

    def param_of(r):
        # the incoming parameter the register holds (moves copy it), or None
        return pidx.get(regval.get(r))

    def as_tail_obj(idx):
        # a parameter used as a base register points at the fields the words touch
        if params[idx][0] in ('u32', 's32', 'void *'):
            params[idx][0] = 'GenTailObj_%08x *' % addr
        return params[idx][0].startswith('GenTailObj_')

    def global_sym(va, kind):
        # relocated lui+addiu (an address) or lui+lw (a global word) in the original
        if kind == 'addr' and va < 0x4767dc:
            nm, decl, expr = 'gen_func_%08x' % va, 'extern void gen_func_%08x(void);' % va, '(void *) gen_func_%08x' % va
        else:
            nm = expr = {'addr': 'gen_arru8_%08x', 'ptr': 'gen_ptr_%08x', 'u16': 'gen_u16_%08x',
                         'u8': 'gen_u8_%08x'}.get(kind, 'gen_data_%08x') % va
            decl = {'addr': 'extern u8 %s[];', 'ptr': 'extern void *%s;', 'u16': 'extern u16 %s;',
                    'u8': 'extern u8 %s;'}.get(kind, 'extern u32 %s;') % nm
        if decl not in sym_externs:
            sym_externs.append(decl)
        return expr

    def mem_va(rs, simm, rel):
        # the global a load/store addresses: lui+lw (LO16 on the access) or through a lui+addiu address
        if rel is not None and rel[0] == 6 and rs in hi_base:
            return (const[rs] + simm + rel[1]) & 0xffffffff
        if rs in addr_of:
            return (addr_of[rs] + simm) & 0xffffffff
        return None

    def as_word(rt):
        # a stored register's value as a guest word
        v = '0u' if rt == 0 else regval.get(rt)
        if v is not None and regtype.get(rt, '').endswith('*'):
            return 'gt_u32_from_ptr(%s)' % v
        return v

    def fold(w, loc):
        """(register, expr, type, {num, hi, va}) the word writes, or None; stores go to pre_stmts."""
        op, rs, rt, rd, simm, imm = decode_delay(w)
        rel = inputs.reloc_at(loc)
        lo16 = rel is not None and rel[0] == 6 and rs in hi_base
        if op == 0 and (w & 0x3f) in (0x21, 0x25):  # addu / or
            if rs == 0 or rt == 0:  # move rd, rs
                src = rs or rt
                if src in regval or src == 0:
                    return (rd, regval.get(src, '0u'), regtype.get(src, 'u32'),
                            {'num': const.get(src), 'hi': hi_base.get(src), 'va': addr_of.get(src)})
            elif rs in regval and rt in regval:
                ptr = regtype.get(rs, '').endswith('*') or regtype.get(rt, '').endswith('*')
                return (rd, '(%s) + (%s)' % (regval[rs], regval[rt]), 'void *' if ptr else 'u32', {})
        elif op == 0x09:  # addiu
            if rs == 0:  # li rt, simm: a constant
                return (rt, '%du' % (simm & 0xffffffff), 'u32', {'num': simm & 0xffffffff})
            if lo16:
                va = (const[rs] + simm + rel[1]) & 0xffffffff
                return (rt, global_sym(va, 'addr'), 'void *', {'va': va})
            if rs in const:
                v = (const[rs] + simm) & 0xffffffff
                return (rt, '%du' % v, 'u32', {'num': v})
            if param_of(rs) is not None:
                src_idx = param_of(rs)
                if simm == 0:
                    return (rt, regval[rs], regtype.get(rs, 'u32'), {})
                # address arithmetic on an object/scalar parameter
                if params[src_idx][0] == 'u32':
                    params[src_idx][0] = 'GenTailObj_%08x *' % addr
                return (rt, '((void *)%s + %d)' % (params[src_idx][1], simm), 'void *', {})
            if rs in regval:
                return (rt, '(%s) + %d' % (regval[rs], simm), 'void *', {})
        elif op == 0x23:  # lw rt, off(rs)
            va = mem_va(rs, simm, rel)
            if va is not None:  # a global word
                ptr = ttype_by_reg.get(rt, 'u32').endswith('*')
                return (rt, global_sym(va, 'ptr' if ptr else 'word'), 'void *' if ptr else 'u32', {})
            if param_of(rs) is not None:
                idx = param_of(rs)
                if as_tail_obj(idx) and simm >= 0:
                    tail_fields[simm] = 'u32'
                    return (rt, '%s->f_%x' % (params[idx][1], simm), 'u32', {})
                return (rt, '0u', 'u32', {})
        elif op == 0x0d:  # ori
            if rs == 0:  # li rt, imm (zero-extended)
                return (rt, '%du' % imm, 'u32', {'num': imm})
            if lo16:
                va = ((const[rs] | imm) + rel[1]) & 0xffffffff
                return (rt, global_sym(va, 'addr'), 'void *', {'va': va})
            if rs in const:
                return (rt, '%du' % (const[rs] | imm), 'u32', {'num': const[rs] | imm})
            if rs in regval:
                return (rt, '(%s) | %du' % (regval[rs], imm), 'u32', {})
        elif op in (0x2b, 0x29, 0x28):  # sw/sh/sb: the store happens before the callee runs
            ftype = {0x2b: 'u32', 0x29: 'u16', 0x28: 'u8'}[op]
            va = mem_va(rs, simm, rel)
            val = as_word(rt)
            if va is not None and val is not None:  # a global
                if op == 0x2b and regtype.get(rt, '').endswith('*'):
                    pre_stmts.append('%s = %s;' % (global_sym(va, 'ptr'), regval[rt]))
                else:
                    pre_stmts.append('%s = (%s) %s;' % (global_sym(va, ftype if op != 0x2b else 'word'), ftype, val))
            elif param_of(rs) is not None and simm >= 0 and as_tail_obj(param_of(rs)):
                idx = param_of(rs)
                tail_fields[simm] = ftype
                if val is not None:
                    cast = '' if val.startswith('gt_u32_from_ptr(') and op == 0x2b else '(%s) ' % ftype
                    pre_stmts.append('%s->f_%x = %s%s;' % (params[idx][1], simm, cast, val))
        elif op == 0x0f:  # lui
            v = (imm << 16) & 0xffffffff
            return (rt, '%du' % v, 'u32', {'num': v, 'hi': rel[1] if rel is not None and rel[0] == 5 else None})
        return None

    for i, w in enumerate(words):
        out = fold(w, addr + 4 * i + (4 if i == len(setup) else 0))  # the `j` sits before the delay slot
        if out is None:
            continue
        reg, expr, typ, meta = out
        regval[reg] = expr
        regtype[reg] = typ
        for d, k in ((const, 'num'), (hi_base, 'hi'), (addr_of, 'va')):
            d.pop(reg, None)
            if meta.get(k) is not None:
                d[reg] = meta[k]
    # A parameter the words moved takes the callee's pointer/float type of the register it ends
    # up in; a GenTailObj parameter is handed over as a pointer.
    for reg, tt in zip(tregs, ttypes):
        idx = param_of(reg)
        if idx is not None and (tt == 'float' or tt.endswith('*')) and params[idx][0] in ('u32', 's32'):
            params[idx][0] = tt
    for reg in regval:
        idx = param_of(reg)
        if idx is not None:
            regtype[reg] = 'void *' if params[idx][0].startswith('GenTailObj_') else params[idx][0]
    # build call arguments for target parameter registers
    callargs = []
    for reg in tregs:
        if reg in regval:
            callargs.append(regval[reg])
        else:
            # keep prototype/register arity; unknown incoming register behaves as 0.
            callargs.append('0u')
    fn = '%s_tail_%08x' % (prefix, addr)
    callee = '%s_tailcallee_%08x_%08x' % (prefix, addr, target)
    # A void callee leaves v0 as the call found it. A setup thunk's arguments may be built in v0
    # by psp-gcc (the original used a0), so it must not claim a u32 return; a plain `j` thunk
    # builds nothing in v0 and keeps its historical u32 return.
    trtype = 'void' if setup and tret.strip() == 'void' else _map_type(tret)
    rtype = trtype
    pdecl = ', '.join(_fmt(t, n) for t, n in params) if params else 'void'
    call_types = []
    for i, reg in enumerate(tregs):
        ct = regtype.get(reg, 'u32')
        if ttypes[i] == 'float':
            ct = 'float'
        call_types.append(ct)
    tpdecl = ', '.join(_fmt(ct, 'value%d' % (i + 1))
                       for i, ct in enumerate(call_types)) if call_types else 'void'
    proto = '%s %s(%s)' % (rtype, fn, pdecl)
    cproto = '%s %s(%s)' % (trtype, callee, tpdecl)
    callargs_fmt = []
    for i, a in enumerate(callargs):
        ct = call_types[i]
        if ct == 'float' and a.strip() in ('0u', '0'):
            callargs_fmt.append('0.0f')
        elif ct.endswith('*') and a.strip() in ('0u', '0'):
            callargs_fmt.append('((%s)0)' % ct)
        else:
            callargs_fmt.append(a)
    call = '%s(%s)' % (callee, ', '.join(callargs_fmt))
    silence = ''.join('    (void)%s;\n' % n for _, n in params)
    body = silence + ''.join('    %s\n' % s for s in pre_stmts)
    body += ('    %s;\n' % call) if rtype == 'void' else ('    return %s;\n' % call)
    extern = 'extern %s;' % cproto
    parts = []
    need_tail_obj = any('GenTailObj_%08x' % addr in t for t, _ in params)
    if tail_fields or need_tail_obj:
        lines = ['struct GenTailObj_%08x {' % addr]
        cur = 0
        for off in sorted(tail_fields):
            if off > cur:
                lines.append('    u8 pad_%x[%d];' % (cur, off - cur))
            ftype = tail_fields[off]
            lines.append('    %s f_%x;' % (ftype, off))
            cur = off + {'u32': 4, 'u16': 2, 'u8': 1}.get(ftype, 4)
        if cur == 0:
            lines.append('    u8 pad_0[1];')
        lines.append('};')
        lines.append('typedef struct GenTailObj_%08x GenTailObj_%08x;' % (addr, addr))
        parts.append('\n'.join(lines))
    src = ('/* GT PSP EBOOT 0x%08x - true tail call to 0x%08x. */\n'
           '#include "%s.h"\n\n%s\n{\n%s}\n') % (addr, target, header_name, proto, body)
    return {
        'src': src,
        'proto': proto + ';',
        'externs': [extern] + sym_externs,
        'structs': [],
        'header_parts': parts,
        'name': fn,
        'target': target,
        'special': 'tail',
    }


def gen_amt911_simple(inputs, row, fmeta, addr, prefix, header_name):
    """Handle simple amt911 hot_leaves wrappers whose Ghidra signature is wrong."""
    ab = inputs.amt911_body(addr)
    if not ab:
        return None
    body = ab[0]
    m = re.search(r'void\s+func_[0-9A-Fa-f]+\([^)]*\)\s*\{\s*store_float_arg\(rt,\s*ctx,\s*0x([0-9a-fA-F]{8})u?\)\s*;\s*\}', body)
    if m:
        va = int(m.group(1), 16)
        off = va - 0x08804000 if va >= 0x08804000 else va
        sym = 'gen_fdata_%08x' % off
        fn = '%s_fstore_%08x' % (prefix, addr)
        proto = 'void %s(float value)' % fn
        src = ('/* GT PSP EBOOT 0x%08x - stores the f12 argument into EBOOT 0x%08x (amt911 evidence). */\n'
               '#include "%s.h"\n\n%s\n{\n    %s = value;\n    return;\n}\n') % (addr, off, header_name, proto, sym)
        return {
            'src': src, 'proto': proto + ';',
            'externs': ['extern float %s;' % sym],
            'structs': [], 'header_parts': [], 'name': fn, 'special': 'fstore',
        }
    return None


def _pmf_trampoline(inputs, addr):
    """True when the EBOOT function is only a dispatch: at most 24 words, no `jal`, and exactly one
    indirect transfer (jalr, or jr through a register other than ra). The decompiler's `>> 1` and
    function-pointer call also appear in property getters/setters, searches and math that merely
    read a member-function pointer; the template body would replace those with a wrong function."""
    size = (inputs.funcs.get(addr) or {}).get('size') or 0
    if not size or size > 24 * 4:
        return False
    indirect = 0
    for k in range(0, size, 4):
        w = inputs.word(addr + k)
        if w is None or (w >> 26) == 3:          # jal
            return False
        if (w >> 26) == 0 and (w & 0x3f) in (8, 9) and not ((w & 0x3f) == 8 and (w >> 21) & 31 == 31):
            indirect += 1
    return indirect == 1


def gen_pmf(inputs, row, fmeta, addr, prefix, header_name):
    """Detect and emit the member-function surrogate (PMF) dispatch shape."""
    text = inputs.decomp_text(addr) or ''
    if '>> 1' not in text or not re.search(r'\(\*.*\)\s*\(', text):
        return None
    if not _pmf_trampoline(inputs, addr):
        return None
    m = re.search(r'param_2\s*\+\s*(0x[0-9a-fA-F]+)', text)
    if not m:
        return None
    fn = '%s_pmf_%08x' % (prefix, addr)
    structs = [
        'typedef struct GenPmfTarget { u32 pad_00; u32 function_04; u32 adjust_08; } GenPmfTarget;',
        'typedef struct GenPmfObject { const u8 *vtable; } __attribute__((packed)) GenPmfObject;',
        'typedef void (*GenPmfDispatchFn)(GenPmfObject *receiver, u32 arg);',
        'typedef struct GenPmfDispatchSlot { GenPmfDispatchFn fn; } __attribute__((packed)) GenPmfDispatchSlot;',
    ]
    helpers = [
        'static __inline__ __attribute__((unused)) GenPmfObject *gen_pmf_adjust(GenPmfObject *object, u32 adjust)\n'
        '{\n    return (GenPmfObject *)((u8 *)object + (u32)((s32)adjust >> 1));\n}',
        'static __inline__ __attribute__((unused)) GenPmfDispatchFn gen_pmf_fn(const GenPmfObject *object, u32 function, u32 adjust)\n'
        '{\n    if ((adjust & 1u) != 0u)\n'
        '        return ((const GenPmfDispatchSlot *)((const u8 *)object->vtable + function))->fn;\n'
        '    { union { u32 word; GenPmfDispatchFn fn; } u; u.word = function; return u.fn; }\n}',
    ]
    proto = 'void %s(GenPmfObject *self, const GenPmfTarget *target, u32 arg)' % fn
    body = ('    u32 adjust = target->adjust_08;\n'
            '    GenPmfObject *receiver = gen_pmf_adjust(self, adjust);\n'
            '    GenPmfDispatchFn fn = gen_pmf_fn(receiver, target->function_04, adjust);\n\n'
            '    fn(receiver, arg);\n')
    src = ('/* GT PSP EBOOT 0x%08x - member-function dispatch through a PMF descriptor. */\n'
           '#include "%s.h"\n\n%s\n{\n%s}\n') % (addr, header_name, proto, body)
    return {
        'src': src, 'proto': proto + ';', 'externs': [], 'structs': structs,
        'header_parts': helpers, 'name': fn, 'special': 'pmf',
    }
