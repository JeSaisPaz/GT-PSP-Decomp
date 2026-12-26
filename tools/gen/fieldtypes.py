"""Recover float field offsets for incoming object parameters, and float globals, from EBOOT code."""
import bisect
import struct

try:
    from capstone import Cs, CS_ARCH_MIPS, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN
    from capstone.mips import MIPS_OP_MEM, MIPS_OP_REG, MIPS_OP_IMM
except Exception:  # pragma: no cover
    Cs = None

FLOAT_LOAD = {'lwc1', 'l.s'}
FLOAT_STORE = {'swc1', 's.s'}

# Load/store opcodes by access class (Allegrex: single-precision FPU, VFPU in the cop2/ldc slots).
_GPR_MEM = {0x20: 1, 0x24: 1, 0x28: 1, 0x21: 2, 0x25: 2, 0x29: 2,
            0x23: 4, 0x2b: 4, 0x22: 4, 0x26: 4, 0x2a: 4, 0x2e: 4}
_FPU_MEM = {0x31, 0x39}                        # lwc1 / swc1
_VFPU_MEM = {0x32: 4, 0x3a: 4, 0x36: 16, 0x3e: 16, 0x35: 16, 0x3d: 16}   # lv.s sv.s lv.q sv.q lvl/lvr svl/svr
_CALLER_SAVED = set(range(1, 16)) | {24, 25, 31}


def _gpr_written(w):
    """GPR an instruction writes (None when it writes none); approximate, for address tracking."""
    op = w >> 26
    rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    if op == 0:
        fn = w & 0x3f
        if fn in (0x08, 0x0c, 0x0d, 0x0f, 0x11, 0x13, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x2e, 0x2f):
            return None      # jr, syscall, break, sync, mthi/mtlo, mult/div, madd/msub
        return rd
    if op == 0x1f:
        return rd if (w & 0x3f) == 0x20 else rt     # bshfl (seb/seh/wsbh/bitrev) vs ext/ins
    if op == 0x1c:
        return rd
    if op == 0x03:
        return 31
    if op == 0x01:
        return 31 if rt in (0x10, 0x11, 0x12, 0x13) else None
    if 0x08 <= op <= 0x0f or 0x20 <= op <= 0x26:
        return rt
    if op == 0x11 and rs in (0, 2):     # mfc1 / cfc1
        return rt
    if op == 0x12 and rs in (0, 2, 3):  # mfc2-style VFPU moves to a GPR
        return rt
    return None


def scan_global_access(inputs):
    """Every relocated access the original makes to a global, by ELF address.

    Returns {addr: {'fpu': n, 'vfpu': n, 'gpr': n}}. An access is a load/store whose address is a
    HI16/LO16 relocation pair (`lui r,%hi(X); lwc1 $f,%lo(X)(r)`), or a load/store through a register
    that a relocated `addiu r,r,%lo(X)` set up shortly before (`off(r)` then counts at X+off).
    Relocations whose address base is the data segment are resolved against that segment's address.
    """
    cached = getattr(inputs, '_global_access', None)
    if cached is not None:
        return cached
    d = inputs.eboot
    phoff, phnum = struct.unpack_from('<I', d, 0x1C)[0], struct.unpack_from('<H', d, 0x2C)[0]
    segs = [struct.unpack_from('<IIIIIIII', d, phoff + i * 32) for i in range(phnum)]
    shoff, shnum = struct.unpack_from('<I', d, 0x20)[0], struct.unpack_from('<H', d, 0x30)[0]
    his, los = [], []
    for i in range(shnum):
        sh = struct.unpack_from('<IIIIII', d, shoff + i * 40)
        if sh[1] != 0x700000A0:
            continue
        for off, info in struct.iter_unpack('<II', d[sh[4]:sh[4] + sh[5]]):
            rtype, oseg, aseg = info & 0xFF, (info >> 8) & 0xFF, (info >> 16) & 0xFF
            if rtype not in (5, 6) or oseg != 0 or aseg >= len(segs):
                continue
            loc = segs[0][2] + off
            w = struct.unpack_from('<I', d, segs[0][1] + off)[0]
            if rtype == 5:
                his.append((loc, (w >> 16) & 31, w & 0xFFFF, segs[aseg][2]))
            else:
                los.append((loc, w))
    his.sort()
    los.sort()
    starts = sorted(inputs.funcs)
    text_off = segs[0][1]

    def word(va):
        return struct.unpack_from('<I', d, text_off + va)[0]

    acc = {}

    def add(addr, kind, n=1):
        ent = acc.setdefault(addr & 0xFFFFFFFF, {'fpu': 0, 'vfpu': 0, 'gpr': 0, 'fpu_int': 0})
        ent[kind] += n

    def loads_int_word(va, freg):
        """lwc1 at va whose FPR is first used by cvt.s.w: an integer moved through the FPU."""
        for k in range(1, 9):
            w2 = word(va + 4 * k)
            if (w2 >> 26) != 0x11:
                if (w2 >> 26) == 0x39 and ((w2 >> 16) & 31) == freg:
                    return False        # swc1 of the same register: a word copy
                continue
            fmt, ft, fs = (w2 >> 21) & 31, (w2 >> 16) & 31, (w2 >> 11) & 31
            if fmt == 0x14 and (w2 & 0x3f) == 0x20 and fs == freg:
                return True             # cvt.s.w
            if fmt == 0 and fs == freg:
                return True             # mfc1: the word goes to a GPR as bits
            if fs == freg or (fmt == 0x10 and ft == freg):
                return False
        return False

    def classify(w, addr, va=None):
        op = w >> 26
        if op in _FPU_MEM:
            if op == 0x31 and va is not None and loads_int_word(va, (w >> 16) & 31):
                add(addr, 'fpu_int')
                return
            add(addr, 'fpu')
        elif op in _VFPU_MEM:
            for k in range(0, _VFPU_MEM[op], 4):
                add(addr + k, 'vfpu')
        elif op in _GPR_MEM:
            add(addr, 'gpr')

    j = 0
    last = {}
    for loc, w in los:
        while j < len(his) and his[j][0] < loc:
            last[his[j][1]] = (his[j][2], his[j][3])
            j += 1
        base_reg = (w >> 21) & 31
        if base_reg not in last:
            continue
        hi, seg_base = last[base_reg]
        lo = w & 0xFFFF
        op = w >> 26
        if op == 0x0d:      # ori: %hi | %lo
            addr = ((hi << 16) | lo) + seg_base
        else:
            addr = (hi << 16) + (lo - 0x10000 if lo & 0x8000 else lo) + seg_base
        if op not in (0x09, 0x0d):
            classify(w, addr, loc)
            continue
        # addiu/ori: follow the register holding the address within the function
        reg = (w >> 16) & 31
        k = bisect.bisect_right(starts, loc)
        end = starts[k] if k < len(starts) else loc + 4 * 64
        stop_after = None
        va = loc + 4
        while va < min(end, loc + 4 * 64):
            w2 = word(va)
            op2 = w2 >> 26
            if (op2 in _GPR_MEM or op2 in _FPU_MEM or op2 in _VFPU_MEM) and ((w2 >> 21) & 31) == reg:
                disp = w2 & 0xFFFF
                classify(w2, addr + (disp - 0x10000 if disp & 0x8000 else disp), va)
            if stop_after is not None and va >= stop_after:
                break
            if op2 == 0x03 or (op2 == 0 and (w2 & 0x3f) == 0x09):          # jal / jalr
                if reg in _CALLER_SAVED:
                    stop_after = va + 4
            elif op2 == 0x02 or (op2 == 0 and (w2 & 0x3f) == 0x08):        # j / jr
                stop_after = va + 4
            if _gpr_written(w2) == reg:
                break
            va += 4
    inputs._global_access = acc
    return acc


def float_global_addrs(inputs):
    """ELF addresses the original reads and writes only as floats (FPU/VFPU), never through a GPR,
    and never loads into an FPU register only to convert it from an integer (lwc1 + cvt.s.w)."""
    return {a for a, c in scan_global_access(inputs).items()
            if (c['fpu'] or c['vfpu']) and not c['gpr'] and not c['fpu_int']}


def scan_float_fields(inputs, addr, deep=False):
    """Return float field offsets from EBOOT lwc1/swc1 use.

    Without deep=True returns {param_index: set(offsets)} for direct fields.
    With deep=True returns {'direct': {...}, 'nested': {(param_index, path_tuple): set(offsets)}}
    where path_tuple is the sequence of pointer-field offsets dereferenced before the field.
    """
    if Cs is None:
        return {'direct': {}, 'nested': {}} if deep else {}
    meta = inputs.funcs.get(addr) or {}
    size = meta.get('size') or 0
    if not size:
        return {'direct': {}, 'nested': {}} if deep else {}
    code = inputs.code_bytes(addr, size)
    if not code:
        return {'direct': {}, 'nested': {}} if deep else {}
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    try:
        insns = list(md.disasm(code, addr))
    except Exception:
        return {'direct': {}, 'nested': {}} if deep else {}
    # alias[reg] = ('ptr', param_idx, loaded_field_path, base_offset)
    alias = {'a0': ('ptr', 0, (), 0), 'a1': ('ptr', 1, (), 0),
             'a2': ('ptr', 2, (), 0), 'a3': ('ptr', 3, (), 0)}
    last_f = {}          # fpr name -> (param_idx, path_tuple, field_offset)
    float_fields = {}
    nested_fields = {}
    def rname(op):
        return md.reg_name(op.reg)
    def mark(p, path, off):
        if path:
            nested_fields.setdefault((p, path), set()).add(off)
        else:
            float_fields.setdefault(p, set()).add(off)
    for ins in insns:
        m = ins.mnemonic
        ops = ins.operands
        if m in ('move', 'or', 'addu', 'daddu') and len(ops) >= 2 and ops[0].type == MIPS_OP_REG:
            dst = rname(ops[0])
            if m in ('move', 'or') and len(ops) >= 2 and ops[1].type == MIPS_OP_REG:
                src = rname(ops[1])
                if src in alias:
                    alias[dst] = alias[src]
                else:
                    alias.pop(dst, None)
                continue
            if len(ops) >= 3 and ops[1].type == MIPS_OP_REG and ops[2].type == MIPS_OP_REG:
                r1, r2 = rname(ops[1]), rname(ops[2])
                if r2 == 'zero' and r1 in alias:
                    alias[dst] = alias[r1]
                elif r1 == 'zero' and r2 in alias:
                    alias[dst] = alias[r2]
                else:
                    alias.pop(dst, None)
                continue
        if m in ('addiu', 'daddiu') and len(ops) >= 3 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_REG and ops[2].type == MIPS_OP_IMM:
            dst, base, imm = rname(ops[0]), rname(ops[1]), ops[2].imm
            if base in alias:
                p, path, cur = alias[base][1], alias[base][2], alias[base][3]
                alias[dst] = ('ptr', p, path, cur + imm)
            else:
                alias.pop(dst, None)
            continue
        if m == 'lw' and len(ops) >= 2 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_MEM:
            dst = rname(ops[0])
            b = md.reg_name(ops[1].mem.base)
            disp = ops[1].mem.disp
            if b in alias and dst != b:
                p, path, cur = alias[b][1], alias[b][2], alias[b][3]
                alias[dst] = ('ptr', p, path + (cur + disp,), 0)
            else:
                alias.pop(dst, None)
            continue
        if m in FLOAT_LOAD and len(ops) >= 2 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_MEM:
            fd = rname(ops[0])
            b = md.reg_name(ops[1].mem.base)
            disp = ops[1].mem.disp
            if b in alias:
                p, path, cur = alias[b][1], alias[b][2], alias[b][3]
                last_f[fd] = (p, path, cur + disp)
            else:
                last_f.pop(fd, None)
            continue
        if m in FLOAT_STORE and len(ops) >= 2 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_MEM:
            fs = rname(ops[0])
            b = md.reg_name(ops[1].mem.base)
            disp = ops[1].mem.disp
            if b in alias:
                p, path, cur = alias[b][1], alias[b][2], alias[b][3]
                mark(p, path, cur + disp)
            if fs in last_f:
                p, path, off = last_f[fs]
                mark(p, path, off)
            continue
        if m.startswith('cvt.s.') and len(ops) >= 2 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_REG:
            fd, fs = rname(ops[0]), rname(ops[1])
            last_f.pop(fs, None)
            last_f.pop(fd, None)
            continue
        if m in ('add.s', 'sub.s', 'mul.s', 'div.s', 'mov.s', 'neg.s', 'abs.s', 'sqrt.s',
                 'madd.s', 'msub.s') or m.startswith('c.'):
            for op in ops:
                if op.type == MIPS_OP_REG:
                    nm = rname(op)
                    if nm in last_f:
                        p, path, off = last_f.pop(nm)
                        mark(p, path, off)
            if m not in ('c.eq.s', 'c.lt.s', 'c.le.s') and ops and ops[0].type == MIPS_OP_REG:
                last_f.pop(rname(ops[0]), None)
            continue
        if m in ('jr', 'j', 'jal', 'jalr') or m.startswith('b'):
            # Any float load still live across a call/return is a float value
            # (return value or float argument in f12-f19).
            for _f, (p, path, off) in list(last_f.items()):
                mark(p, path, off)
            last_f.clear()
            continue
        if ops and ops[0].type == MIPS_OP_REG and m not in ('nop', 'sync', 'pref', 'cache', 'lw', 'sw', 'lb', 'lbu', 'lh', 'lhu', 'sb', 'sh', 'lwl', 'lwr', 'swl', 'swr'):
            last_f.pop(rname(ops[0]), None)
    for _f, (p, path, off) in last_f.items():
        mark(p, path, off)
    if deep:
        return {'direct': float_fields, 'nested': nested_fields}
    return float_fields


def scan_unsigned_fields(inputs, addr):
    """Return zero-extended lbu/lhu field accesses by incoming param.

    Result: {'direct': {param_idx: {off: 'u8'|'u16'}},
             'nested': {(param_idx, path_tuple): {off: type}}}
    """
    if Cs is None:
        return {'direct': {}, 'nested': {}}
    meta = inputs.funcs.get(addr) or {}
    size = meta.get('size') or 0
    if not size:
        return {'direct': {}, 'nested': {}}
    code = inputs.code_bytes(addr, size)
    if not code:
        return {'direct': {}, 'nested': {}}
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    try:
        insns = list(md.disasm(code, addr))
    except Exception:
        return {'direct': {}, 'nested': {}}
    alias = {'a0': ('ptr', 0, (), 0), 'a1': ('ptr', 1, (), 0),
             'a2': ('ptr', 2, (), 0), 'a3': ('ptr', 3, (), 0)}
    direct = {}
    nested = {}
    def rname(op):
        return md.reg_name(op.reg)
    for ins in insns:
        m = ins.mnemonic
        ops = ins.operands
        if m in ('move', 'or', 'addu', 'daddu') and len(ops) >= 2 and ops[0].type == MIPS_OP_REG:
            dst = rname(ops[0])
            if m in ('move', 'or') and len(ops) >= 2 and ops[1].type == MIPS_OP_REG:
                src = rname(ops[1])
                if src in alias:
                    alias[dst] = alias[src]
                else:
                    alias.pop(dst, None)
                continue
            if len(ops) >= 3 and ops[1].type == MIPS_OP_REG and ops[2].type == MIPS_OP_REG:
                r1, r2 = rname(ops[1]), rname(ops[2])
                if r2 == 'zero' and r1 in alias:
                    alias[dst] = alias[r1]
                elif r1 == 'zero' and r2 in alias:
                    alias[dst] = alias[r2]
                else:
                    alias.pop(dst, None)
                continue
        if m in ('addiu', 'daddiu') and len(ops) >= 3 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_REG and ops[2].type == MIPS_OP_IMM:
            dst, base, imm = rname(ops[0]), rname(ops[1]), ops[2].imm
            if base in alias:
                p, path, cur = alias[base][1], alias[base][2], alias[base][3]
                alias[dst] = ('ptr', p, path, cur + imm)
            else:
                alias.pop(dst, None)
            continue
        if m == 'lw' and len(ops) >= 2 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_MEM:
            dst = rname(ops[0])
            b = md.reg_name(ops[1].mem.base)
            disp = ops[1].mem.disp
            if b in alias and dst != b:
                p, path, cur = alias[b][1], alias[b][2], alias[b][3]
                alias[dst] = ('ptr', p, path + (cur + disp,), 0)
            else:
                alias.pop(dst, None)
            continue
        if m in ('lbu', 'lhu') and len(ops) >= 2 and ops[0].type == MIPS_OP_REG and ops[1].type == MIPS_OP_MEM:
            dst = rname(ops[0])
            b = md.reg_name(ops[1].mem.base)
            disp = ops[1].mem.disp
            typ = 'u8' if m == 'lbu' else 'u16'
            if b in alias:
                p, path, cur = alias[b][1], alias[b][2], alias[b][3]
                off = cur + disp
                if path:
                    nested.setdefault((p, path), {})[off] = typ
                else:
                    direct.setdefault(p, {})[off] = typ
            alias.pop(dst, None)
            continue
        if ops and ops[0].type == MIPS_OP_REG and m not in ('sw', 'sb', 'sh', 'swc1', 'nop', 'sync', 'pref', 'cache'):
            alias.pop(rname(ops[0]), None)
    return {'direct': direct, 'nested': nested}


def function_returns_float(inputs, addr):
    """True when EBOOT return paths leave the result in f0 (not v0/v1)."""
    if Cs is None:
        return False
    meta = inputs.funcs.get(addr) or {}
    size = meta.get('size') or 0
    if not size:
        return False
    code = inputs.code_bytes(addr, size)
    if not code:
        return False
    md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
    md.detail = True
    try:
        insns = list(md.disasm(code, addr))
    except Exception:
        return False
    if not insns:
        return False
    def rname(op):
        return md.reg_name(op.reg)
    def written_ret(ins):
        m = ins.mnemonic
        ops = ins.operands
        if (m in ('sw', 'sb', 'sh', 'swc1', 'swl', 'swr', 'jr', 'j', 'jal', 'jalr',
                  'nop', 'sync', 'cache', 'pref', 'break', 'syscall')
                or m.startswith(('b', 'j'))):
            return []
        if m in ('mtc1', 'dmtc1'):
            dst = ops[1] if len(ops) >= 2 else None
        elif m in ('mfc1', 'dmfc1'):
            dst = ops[0] if ops else None
        else:
            dst = ops[0] if ops else None
        if dst is None or getattr(dst, 'type', None) != MIPS_OP_REG:
            return []
        nm = rname(dst)
        return [nm] if nm in ('v0', 'v1', 'f0') else []
    float_votes = 0
    int_votes = 0
    for i, ins in enumerate(insns):
        if ins.mnemonic not in ('jr', 'jalr'):
            continue
        if not ins.operands or ins.operands[0].type != MIPS_OP_REG:
            continue
        if rname(ins.operands[0]) != 'ra':
            continue
        if i + 1 < len(insns) and insns[i + 1].mnemonic in ('jr', 'jalr'):
            continue
        found = None
        lo = max(0, i - 8)
        hi = min(len(insns) - 1, i + 1)
        for j in range(hi, lo - 1, -1):
            wr = written_ret(insns[j])
            if wr:
                found = wr[-1]
                break
        if found == 'f0':
            float_votes += 1
        elif found in ('v0', 'v1'):
            int_votes += 1
    return float_votes > 0 and float_votes >= int_votes
