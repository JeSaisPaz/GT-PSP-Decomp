#!/usr/bin/env python3
"""Audit load width/sign (MIPS lb/lbu/lh/lhu/lw + seb/seh/andi) and comparison signedness
against the compiled x86-64 rewrite objects, function by function.

Usage:
  width_sign_audit.py [--objects DIR] [--manifest FILE] [--out TSV] [--only 0xADDR,...]
                       [--sample N]
This is a heuristic first pass: pointer loads are paired by their memory displacement
inside each function (stack bases excluded); RIP-relative/global loads are paired by
function-level count; comparisons are paired by signed/unsigned condition counts.
"""
import argparse, json, re, struct, sys
from collections import Counter, defaultdict
from pathlib import Path

try:
    from capstone import Cs, CS_ARCH_MIPS, CS_ARCH_X86, CS_MODE_MIPS32, CS_MODE_LITTLE_ENDIAN, CS_MODE_64
    from capstone.mips import MIPS_OP_MEM, MIPS_OP_REG
    from capstone.x86 import X86_OP_MEM, X86_OP_REG, X86_REG_RSP, X86_REG_RIP
except Exception as e:
    sys.exit(f"capstone required: {e}")

ROOT = Path(__file__).resolve().parents[2]
LOAD = 0x08804000
EB = ROOT / "build/EBOOT.relocated.BIN"
FUNCS = ROOT / "decomp/functions.jsonl"

# ---- EBOOT image / functions
def load_eb():
    d = EB.read_bytes()
    phoff = struct.unpack_from("<I", d, 28)[0]
    phent, phnum = struct.unpack_from("<HH", d, 42)
    segs = []
    for i in range(phnum):
        p = struct.unpack_from("<8I", d, phoff + i * phent)
        if p[0] == 1 and p[4]:
            segs.append((p[2], p[1], p[4]))
    return d, segs

def read_eb(segs, d, va, n):
    for v, off, sz in segs:
        if v <= va and va + n <= v + sz:
            o = off + va - v
            return d[o:o + n]
    return b""

def function_sizes():
    out = {}
    for line in FUNCS.open():
        r = json.loads(line)
        out[int(r["addr"], 16)] = r["size"]
    return out

# ---- capstone helpers
mips_md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_LITTLE_ENDIAN)
mips_md.detail = True
x86_md = Cs(CS_ARCH_X86, CS_MODE_64)
x86_md.detail = True

MIPS_LOAD = {"lb": (1, "s"), "lbu": (1, "u"), "lh": (2, "s"), "lhu": (2, "u"),
             "lw": (4, None), "lwl": (4, None), "lwr": (4, None)}
MIPS_REG = {0: "zero"}
# register name variants include '$v0' in capstone mips
def mreg(name):
    return name.lstrip("$")

def mips_loads(code, base):
    insns = list(mips_md.disasm(code, base))
    out = []
    const = {}
    for idx, ins in enumerate(insns):
        mn = ins.mnemonic; ops = ins.operands
        # track data-address constants formed by lui/addiu/ori/move
        def reg(i): return mreg(ins.reg_name(ops[i].reg)) if len(ops) > i and ops[i].type == MIPS_OP_REG else None
        if mn == "lui" and len(ops) >= 2 and ops[1].type == 2:
            const[reg(0)] = (ops[1].imm & 0xffff) << 16
            continue
        if mn in ("addiu", "addi") and len(ops) >= 3 and ops[2].type == 2:
            r = reg(0); rs = reg(1)
            if rs in const: const[r] = (const[rs] + ops[2].imm) & 0xffffffff
            else: const.pop(r, None)
            continue
        if mn == "ori" and len(ops) >= 3 and ops[2].type == 2:
            r = reg(0); rs = reg(1)
            if rs in const: const[r] = (const[rs] | ops[2].imm) & 0xffffffff
            else: const.pop(r, None)
            continue
        if mn == "move" and len(ops) >= 2:
            r = reg(0); rs = reg(1)
            if rs in const: const[r] = const[rs]
            else: const.pop(r, None)
            continue
        if mn in MIPS_LOAD:
            if len(ops) < 2 or ops[1].type != MIPS_OP_MEM:
                continue
            base_r = mreg(ins.reg_name(ops[1].mem.base))
            if base_r in ("sp", "gp"):
                continue
            w, sg = MIPS_LOAD[mn]
            dst = reg(0)
            for j in range(idx + 1, min(idx + 9, len(insns))):
                n = insns[j]; no = n.operands; nm = n.mnemonic
                if dst is None: break
                def rdest(insn):
                    o = insn.operands
                    if not o or o[0].type != MIPS_OP_REG: return None
                    if insn.mnemonic in ("sb", "sh", "sw", "swc1", "beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez", "jal", "j", "jr"): return None
                    return mreg(insn.reg_name(o[0].reg))
                srcsame = len(no) >= 2 and no[1].type == MIPS_OP_REG and mreg(n.reg_name(no[1].reg)) == dst
                if nm in ("seb", "seh") and no and no[0].type == MIPS_OP_REG and srcsame:
                    w = 1 if nm == "seb" else 2; sg = "s"; break
                if nm == "andi" and len(no) >= 3 and no[0].type == MIPS_OP_REG and srcsame:
                    if no[2].type == 2 and no[2].imm in (0xff, 0xffff):
                        w = 1 if no[2].imm == 0xff else 2; sg = "u"
                    break
                if nm == "sra" and len(no) >= 3 and no[0].type == MIPS_OP_REG and srcsame:
                    if no[2].type == 2 and no[2].imm in (24, 16):
                        w = 1 if no[2].imm == 24 else 2; sg = "s"
                    break
                if rdest(n) == dst:
                    if nm in MIPS_LOAD and len(no) >= 2:
                        # another narrow load into the same register on the other branch; keep looking for a common extension
                        continue
                    break  # loaded value was modified before any adjustment
                if any(o.type == MIPS_OP_REG and mreg(n.reg_name(o.reg)) == dst for o in no):
                    break  # consumed without widening: leave original width/sign
            disp = ops[1].mem.disp
            sens = True
            for j in range(idx + 1, min(idx + 60, len(insns))):
                n = insns[j]; no = n.operands; nm = n.mnemonic
                if dst is None: break
                uses = any(o.type == MIPS_OP_REG and mreg(n.reg_name(o.reg)) == dst for o in no[:1])
                srcs = any(o.type == MIPS_OP_REG and mreg(n.reg_name(o.reg)) == dst for o in no[1:])
                if nm in ("sb", "sh") and uses:
                    sens = False; break
                if nm in ("beqz", "bnez") and uses:
                    sens = False; break
                if nm in ("beq", "bne"):
                    other = [o for o in no if o.type == MIPS_OP_REG and mreg(n.reg_name(o.reg)) != dst]
                    if uses and other and mreg(n.reg_name(other[0].reg)) == "zero":
                        sens = False; break
                # narrow arithmetic followed only by a same-width store is unobservable beyond low bits
                if nm in ("addiu", "addi", "andi", "ori", "xori") and uses and srcs and len(no) >= 3 and no[0].type == MIPS_OP_REG:
                    dr = mreg(n.reg_name(no[0].reg))
                    stored = False
                    for k in range(j + 1, min(j + 6, len(insns))):
                        nn = insns[k]; nno = nn.operands
                        if nn.mnemonic in ("sb", "sh") and nno and nno[0].type == MIPS_OP_REG and mreg(nn.reg_name(nno[0].reg)) == dr:
                            stored = True; break
                        if any(o.type == MIPS_OP_REG and mreg(nn.reg_name(o.reg)) == dr for o in nno):
                            break
                    if stored:
                        sens = False
                    break
                if uses or srcs:
                    break
                if nm in ("j", "jal", "jr", "jalr"):
                    sens = False; break
                if nm == "ret" or (nm.startswith("b") and not (uses or srcs)):
                    continue
            if base_r in const:
                addr = (LOAD + const[base_r] + disp) & 0xffffffff
                out.append((("g", addr), w, sg, ins.address, f"{ins.mnemonic} {ins.op_str}", sens))
            else:
                out.append((disp, w, sg, ins.address, f"{ins.mnemonic} {ins.op_str}", sens))
            if dst: const.pop(dst, None)
            continue
        # any other instruction writing rd invalidates its constant
        if ops and ops[0].type == MIPS_OP_REG and mn not in ("sw", "sb", "sh", "swc1", "mult", "multu", "div", "divu", "b", "j", "jal", "jalr", "jr", "beq", "bne", "beqz", "bnez", "beql", "bnel", "beqzl", "bnezl", "blez", "bgtz", "bltz", "bgez", "blezl", "bgtzl", "bltzl", "bgezl"):
            const.pop(reg(0), None)
    return out

# canonical physical register name for low-part tracking
def canon_reg(n):
    if not n: return n
    n = n.lower()
    table = {
        "rax":"rax","eax":"rax","ax":"rax","al":"rax","ah":"rax",
        "rbx":"rbx","ebx":"rbx","bx":"rbx","bl":"rbx","bh":"rbx",
        "rcx":"rcx","ecx":"rcx","cx":"rcx","cl":"rcx","ch":"rcx",
        "rdx":"rdx","edx":"rdx","dx":"rdx","dl":"rdx","dh":"rdx",
        "rsi":"rsi","esi":"rsi","si":"rsi","sil":"rsi",
        "rdi":"rdi","edi":"rdi","di":"rdi","dil":"rdi",
        "rbp":"rbp","ebp":"rbp","bp":"rbp","bpl":"rbp",
        "rsp":"rsp","esp":"rsp","sp":"rsp","spl":"rsp",
    }
    if n in table: return table[n]
    m = re.match(r"r(\d+)(?:d|w|b)?$", n)
    if m: return "r"+m.group(1)
    return n

def reg_of(ins, op):
    if op.type == 1:  # X86_OP_REG
        return canon_reg(ins.reg_name(op.reg))
    return None

# x86 load extraction
X86_MOV_SZ = {1: 1, 2: 2, 4: 4, 8: 8}
def x86_loads(code, base, reloc=None):
    """-> list (disp|None|('g',addr), width, sign, addr, text). Sign of narrow loads is
    resolved across later movsx/movzx/mask on the same physical register."""
    insns = list(x86_md.disasm(code, base))
    records = []  # [disp, w, sign, addr, text]
    pending = defaultdict(list)  # canonical reg -> record indices whose sign is undecided
    for idx, ins in enumerate(insns):
        mn = ins.mnemonic; ops = ins.operands
        if not ops:
            continue
        # 0. a movsx/movzx/mask reading a pending register resolves the loaded sign
        if mn in ("movsx", "movsxd", "movsbw", "movsbl", "movsbq", "movswl", "movswq", "movslq", "movzx", "movzbw", "movzbl", "movzbq", "movzwl", "movzwq") and len(ops) >= 2 and ops[1].type == X86_OP_REG:
            srcreg = reg_of(ins, ops[1])
            if srcreg in pending:
                ns = "s" if mn.startswith("movs") else "u"
                for ri in pending.pop(srcreg):
                    records[ri][2] = ns
        # 0b. compare of a pending low register followed by a signed/unsigned jcc/setcc resolves its sign
        if mn in ("cmp", "test") and len(ops) >= 2 and ops[0].type == X86_OP_REG:
            sr = reg_of(ins, ops[0]); csize = ops[0].size
            if sr in pending:
                for j in range(idx + 1, min(idx + 4, len(insns))):
                    m2 = insns[j].mnemonic
                    signed_j = {"jl","jle","jg","jge","setl","setle","setg","setge"}
                    unsigned_j = {"jb","jbe","ja","jae","setb","setbe","seta","setae"}
                    if m2 in signed_j or m2 in unsigned_j:
                        ns = "s" if m2 in signed_j else "u"
                        keep = []
                        for ri in pending[sr]:
                            if records[ri][1] == csize:
                                records[ri][2] = ns
                            else:
                                keep.append(ri)
                        if keep: pending[sr] = keep
                        else: pending.pop(sr, None)
                        break
                    if m2.startswith(("j","call","ret")):
                        break
        # 1. resolve pending narrow loads when this instruction writes/extends their register
        writes = set()
        try:
            _r, wregs = ins.regs_access()
            for r in wregs:
                writes.add(canon_reg(ins.reg_name(r)))
        except Exception:
            if ops[0].type == X86_OP_REG:
                writes.add(reg_of(ins, ops[0]))
        for reg in list(writes):
            if reg not in pending:
                continue
            if mn in ("movsx", "movsxd", "movsbw", "movsbl", "movsbq", "movswl", "movswq", "movslq") and len(ops) >= 2 and ops[1].type == X86_OP_REG and reg_of(ins, ops[1]) == reg:
                for ri in pending.pop(reg):
                    rec = records[ri]; rec[2] = "s"
            elif mn in ("movzx", "movzbw", "movzbl", "movzbq", "movzwl", "movzwq") and len(ops) >= 2 and ops[1].type == X86_OP_REG and reg_of(ins, ops[1]) == reg:
                for ri in pending.pop(reg):
                    rec = records[ri]; rec[2] = "u"
            elif mn == "and" and len(ops) >= 2 and ops[0].type == X86_OP_REG and reg_of(ins, ops[0]) == reg and ops[1].type == 2 and ops[1].imm in (0xff, 0xffff):
                for ri in pending.pop(reg):
                    rec = records[ri]; rec[2] = "u"; rec[1] = 1 if ops[1].imm == 0xff else 2
            else:
                # arithmetic shift of a pending narrow register keeps its signedness
                if mn in ("sar", "sarq", "sarl") and pending.get(reg) and len(ops) >= 2 and ops[0].size in (1, 2):
                    for ri in pending[reg]:
                        if records[ri][1] == ops[0].size:
                            records[ri][2] = "s"
                    pending.pop(reg, None)
                elif mn in ("shr", "shrq", "shrl") and pending.get(reg) and len(ops) >= 2 and ops[0].size in (1, 2):
                    for ri in pending[reg]:
                        if records[ri][1] == ops[0].size:
                            records[ri][2] = "u"
                    pending.pop(reg, None)
                # any real write (except self-move) overwrites the value
                elif not (mn == "mov" and len(ops) >= 2 and ops[1].type == X86_OP_REG and reg_of(ins, ops[1]) == reg):
                    pending.pop(reg, None)
        # 2. classify memory load
        memop = None; sign = None; width = None; dstreg = None
        if mn in ("movsx", "movsxd", "movsbw", "movsbl", "movsbq", "movswl", "movswq", "movslq"):
            if len(ops) >= 2 and ops[1].type == X86_OP_MEM:
                memop = ops[1]; sign = "s"; width = ops[1].size; dstreg = reg_of(ins, ops[0])
        elif mn in ("movzx", "movzbw", "movzbl", "movzbq", "movzwl", "movzwq"):
            if len(ops) >= 2 and ops[1].type == X86_OP_MEM:
                memop = ops[1]; sign = "u"; width = ops[1].size; dstreg = reg_of(ins, ops[0])
        elif mn in ("mov", "movabs"):
            if len(ops) >= 2 and ops[0].type != X86_OP_MEM and ops[1].type == X86_OP_MEM:
                memop = ops[1]; sign = None; width = ops[1].size; dstreg = reg_of(ins, ops[0])
        elif mn.startswith("mov."):
            if len(ops) >= 2 and ops[1].type == X86_OP_MEM:
                memop = ops[1]; sign = None; width = ops[1].size; dstreg = reg_of(ins, ops[0])
        elif mn in ("cmp", "test") or mn.startswith("cmp") or mn.startswith("test"):
            if ops[0].type == X86_OP_MEM:
                memop = ops[0]; sign = None; width = ops[0].size
            elif len(ops) >= 2 and ops[1].type == X86_OP_MEM and ops[0].type != X86_OP_MEM:
                memop = ops[1]; sign = None; width = ops[1].size
        elif mn in ("movss", "movsd", "movups", "movaps", "movdqu", "movdqa", "movq"):
            if len(ops) >= 2 and ops[0].type != X86_OP_MEM and ops[1].type == X86_OP_MEM:
                memop = ops[1]; sign = None; width = ops[1].size
        if memop is None:
            continue
        m = memop.mem
        if m.base == X86_REG_RSP:
            continue
        if m.base == X86_REG_RIP:
            disp = None
            if reloc:
                for roff in range(ins.address, ins.address + ins.size):
                    if roff in reloc:
                        mm = re.search(r"([0-9a-fA-F]{8})$", reloc[roff])
                        if mm:
                            disp = ("g", (LOAD + int(mm.group(1), 16)) & 0xffffffff)
                        break
        else:
            disp = m.disp if m.index == 0 else None
        if width is None:
            continue
        ri = len(records)
        records.append([disp, width, sign, ins.address, f"{mn} {ins.op_str}", True, dstreg, idx])
        if dstreg and width in (1, 2):
            pending[dstreg].append(ri)
        # sensitivity: does a later use depend on bits above the loaded width?
    for rec in records:
        disp, width, sign, iaddr, text, _sens, dstreg, idx = rec
        sens = False
        if dstreg:
            for j in range(idx + 1, min(len(insns) + 10000, len(insns))):
                ni = insns[j]; no = ni.operands; nm = ni.mnemonic
                # does this instruction read/write dstreg?
                reads = writes = False
                try:
                    rr, ww = ni.regs_access()
                    reads = any(canon_reg(ni.reg_name(r)) == dstreg for r in rr)
                    writes = any(canon_reg(ni.reg_name(r)) == dstreg for r in ww)
                except Exception:
                    pass
                if not reads and not writes:
                    continue
                if nm in ("mov", "movabs") and len(no) >= 2 and no[0].type == X86_OP_MEM and no[1].type == X86_OP_REG and reg_of(ni, no[1]) == dstreg:
                    sens = no[0].size > width
                    break
                if nm in ("test", "cmp") and len(no) >= 1 and all((o.type != X86_OP_REG or o.size <= width) for o in no[:2] if o.type in (X86_OP_REG, X86_OP_MEM)):
                    # low-width compare does not consume the value; keep scanning
                    continue
                if nm in ("and",) and len(no) >= 2 and no[0].type == X86_OP_REG and reg_of(ni, no[0]) == dstreg and no[1].type == 2 and no[1].imm <= (1 << (8*width)) - 1:
                    sens = False; break
                if writes and not reads:
                    sens = False; break
                if reads:
                    sens = True; break
        rec[5] = sens
    return [(r[0], r[1], r[2], r[3], r[4], r[5]) for r in records]

def x86_cmp_classes(code, base):
    """Classify conditional branches/setcc after cmp/test as signed ('s') or unsigned ('u')."""
    insns = list(x86_md.disasm(code, base))
    classes = []
    last_cmp = None
    for ins in insns:
        mn = ins.mnemonic
        if mn == "cmp" or mn == "test" or mn.startswith("cmp"):
            last_cmp = (ins.address, f"{mn} {ins.op_str}", ins)
            continue
        if not last_cmp:
            continue
        k = None
        if mn in ("setl", "setle", "setg", "setge", "jl", "jle", "jg", "jge"):
            k = "s"
        elif mn in ("setb", "setbe", "seta", "setae", "jb", "jbe", "ja", "jae"):
            k = "u"
        if k:
            classes.append((k, last_cmp[0], last_cmp[1], ins.address, f"{mn} {ins.op_str}"))
            last_cmp = None
        elif mn.startswith("j") or mn.startswith("call") or mn.startswith("ret"):
            last_cmp = None
    return classes

def mips_cmp_classes(code, base):
    out = []
    for ins in mips_md.disasm(code, base):
        mn = ins.mnemonic
        if mn in ("slt", "slti"):
            out.append("s")
        elif mn in ("sltu", "sltiu"):
            out.append("u")
    return out

def object_text(obj_path, func_addr):
    """Return (text_bytes, base) for the function symbol matching lowest text? Parse ELF64."""
    d = obj_path.read_bytes()
    if d[:4] != b"\x7fELF" or d[4] != 2:
        return None, 0, {}, {}
    shoff = struct.unpack_from("<Q", d, 40)[0]
    shentsize, shnum, shstr = struct.unpack_from("<HHH", d, 58)
    secs = []
    for i in range(shnum):
        p = struct.unpack_from("<IIQQQQIIQQ", d, shoff + i * shentsize)
        secs.append(p)
    # section name strings
    strtab = secs[shstr]
    names = d[strtab[4]:strtab[4] + strtab[5]]
    def sname(off):
        end = names.find(b"\0", off)
        return names[off:end].decode("latin1", "replace")
    text = None; text_idx = None
    symtab = None; strsec = None
    for i, s in enumerate(secs):
        n = sname(s[0])
        if n == ".text":
            text = d[s[4]:s[4] + s[5]]; text_idx = i
    if text is None:
        return None, 0, {}, {}
    for i, s in enumerate(secs):
        n = sname(s[0])
        if n == ".symtab":
            symtab = s
        elif n == ".strtab":
            strsec = s
    if not symtab:
        return text, 0, {}, {}
    snames = d[strsec[4]:strsec[4] + strsec[5]]
    def gname(i):
        if i == 0: return ""
        o = i * 24
        if o + 24 > symtab[5]: return ""
        st_name = struct.unpack_from("<I", d, symtab[4] + o)[0]
        return snames[st_name:].split(b"\0", 1)[0].decode("latin1", "replace") if st_name < len(snames) else ""
    # all symbol names
    sym_names = {}
    for o in range(0, symtab[5], 24):
        st_name = struct.unpack_from("<I", d, symtab[4] + o)[0]
        sym_names[st_name] = snames[st_name:].split(b"\0", 1)[0].decode("latin1", "replace") if st_name < len(snames) else ""
    # relocations: .rela.text / .rel.text -> offset -> symbol
    reloc = {}
    for sec in secs:
        n = sname(sec[0])
        if n in (".rela.text", ".rel.text"):
            rela = n.startswith(".rela")
            entsz = 24 if rela else 16
            sh = sec[4]
            link = sec[6]
            for o in range(sh, sh + sec[5], entsz):
                if rela:
                    off, info, addend = struct.unpack_from("<QQq", d, o)
                else:
                    off, info = struct.unpack_from("<II", d, o)
                symi = info >> 32
                # symbol index from linked symtab (usually same as .symtab)
                # resolve via enclosing section's integer index
                # find linked section's symtab
                symname = ""
                for si, ss in enumerate(secs):
                    if si == link:
                        lnkoff = ss[4]
                        # link is symbol table section index; use its strtab
                        st = ss
                        if off - ss[4] if False else True:
                            pass
                # simpler: use linked section's strtab and symtab
                ls = secs[link]
                # find name of ls via section names; get its strtab link
                lname = sname(ls[0])
                strsec2 = secs[ls[6]]
                s2 = d[strsec2[4]:strsec2[4] + strsec2[5]]
                eoff = ls[4] + symi * 24
                if eoff + 24 <= ls[4] + ls[5]:
                    st_name = struct.unpack_from("<I", d, eoff)[0]
                    symname = s2[st_name:].split(b"\0", 1)[0].decode("latin1", "replace")
                if symname:
                    reloc[off] = symname
    best = None
    for off in range(symtab[4], symtab[4] + symtab[5], 24):
        st_name, st_info, st_other, st_shndx, st_value, st_size = struct.unpack_from("<IBBHQQ", d, off)
        typ = st_info & 0xf
        if typ == 2 and st_shndx == text_idx and st_size:
            name = snames[st_name:].split(b"\0", 1)[0].decode("latin1", "replace") if st_name < len(snames) else ""
            score = 0
            m = re.search(r"([0-9a-fA-F]{8})$", name)
            if m and int(m.group(1), 16) == func_addr:
                score += 2
            if best is None or score > best[0] or (score == best[0] and st_size > best[2]):
                best = (score, st_value, st_size, name)
    if best:
        return text[best[1]:best[1] + best[2]], best[1], reloc, sym_names
    return text, 0, reloc, sym_names

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--objects", default=str(ROOT / "work/lanes/main/link/obj"))
    ap.add_argument("--manifest", default=str(ROOT / "config/link_manifest.tsv"))
    ap.add_argument("--out", default=str(ROOT / "work/lanes/pathsa/width_sign.tsv"))
    ap.add_argument("--only", default="")
    ap.add_argument("--sample", type=int, default=0)
    args = ap.parse_args()
    objs = Path(args.objects)
    only = {int(x, 16) for x in args.only.split(",") if x} if args.only else None
    d, segs = load_eb(); sizes = function_sizes()
    rows = []
    stats = Counter()
    for line in open(args.manifest):
        if not line.strip() or line.startswith("#"):
            continue
        a, src = line.split("\t")[:2]
        addr = int(a, 16)
        if only is not None and addr not in only:
            continue
        size = sizes.get(addr)
        if not size:
            continue
        code = read_eb(segs, d, addr, size)
        if not code:
            continue
        # object path: rewrite/foo/bar.c -> obj/foo/bar.o
        rel = src
        if rel.startswith("rewrite/"):
            rel = rel[len("rewrite/"):]
        obj = objs / (rel[:-2] + ".o")
        if not obj.exists():
            continue
        xt, xbase, xreloc, _xsym = object_text(obj, addr)
        if not xt:
            continue
        stats['funcs'] += 1
        ml = mips_loads(code, LOAD + addr)
        xl = x86_loads(xt, 0, xreloc)
        stats['mips_loads'] += len(ml); stats['x64_loads'] += len(xl)
        # pointer loads paired by displacement
        md_map = defaultdict(Counter); xd_map = defaultdict(Counter)
        for disp, w, s, ia, tx, sens in ml:
            if disp != 0 and disp is not None:
                md_map[disp][(w, s)] += 1
        for disp, w, s, ia, tx, sens in xl:
            if disp not in (None, 0):
                xd_map[disp][(w, s)] += 1
        common = set(md_map) & set(xd_map)
        stats['common_keys'] += len(common)
        for disp in sorted(common, key=lambda x: (isinstance(x, tuple), x if isinstance(x, str) else (x[1] if isinstance(x, tuple) else x))):
            mc = md_map[disp]; xc = xd_map[disp]
            # compare explicit sign on same width, and width differences for narrow loads
            for (mw, ms), mn in mc.items():
                for (xw, xs), xn in xc.items():
                    if mw == xw and ms != xs and ms in ("s", "u") and xs in ("s", "u"):
                        # both neutral 4-byte never here; signedness difference
                        mr = next(((ia,t,sens) for dp,w,s,ia,t,sens in ml if dp == disp and w == mw and s == ms), None)
                        xr = next(((ia,t,sens) for dp,w,s,ia,t,sens in xl if dp == disp and w == xw and s == xs), None)
                        if mr and xr and (not mr[2] or not xr[2]):
                            continue
                        cert = 3 if (mn == 1 and xn == 1) else (2 if ms and xs and ms != xs else 1)
                        ev = f"key={disp} mips[{mw},{ms}]x{mn} x64[{xw},{xs}]x{xn} sens={mr[2] if mr else '?'}/{xr[2] if xr else '?'}"
                        rows.append((addr, src, "sign", cert, ev,
                                     f"0x{mr[0]:x}:{mr[1]}" if mr else "",
                                     f"0x{xr[0]:x}:{xr[1]}" if xr else ""))
                    elif mw != xw and mw < 4 and xw < 4:
                        cert = 1 if (mn == 1 and xn == 1) else 0
                        rows.append((addr, src, "width", cert, f"key={disp} mips[{mw},{ms}]x{mn} x64[{xw},{xs}]x{xn}",
                                     next((f'0x{ia:x}:{t}' for dp,w,s,ia,t,_sn in ml if dp == disp and w == mw and s == ms), ""),
                                     next((f'0x{ia:x}:{t}' for dp,w,s,ia,t,_sn in xl if dp == disp and w == xw and s == xs), "")))
        # global/RIP-relative loads: compare overall explicit narrow load counts (excluding disp!=0)
        # (only when original has no pointer matches for that width/sign)
        xg = Counter((w, s) for disp, w, s, ia, tx, _sn in xl if disp is None)
        mg_all = Counter((w, s) for disp, w, s, ia, tx, _sn in ml)
        xall = Counter((w, s) for disp, w, s, ia, tx, _sn in xl)
        # function-level narrow sign mismatch
        for w in (1, 2):
            for ms in ("s", "u"):
                n_m = mg_all.get((w, ms), 0); n_x = xall.get((w, ms), 0)
                if n_m and n_x:
                    opp = "u" if ms == "s" else "s"
                    if (mg_all.get((w, opp), 0) == 0 and xall.get((w, opp), 0) == 0):
                        continue
                # report only if one side has explicit sign and other has opposite/missing
            # only compare when function has RIP globals of this width and original has signed/unsigned narrow
            if w == 1 and xg.get((1, "u"), 0) and mg_all.get((1, "s"), 0) and not xg.get((1, "s"), 0):
                rows.append((addr, src, "global-sign", 1, f"x64 has movzx byte global x{xg[(1,'u')]}, no movsx; mips has lb x{mg_all[(1,'s')]}", "lb", "movzx byte [rip+...]"))
            if w == 2 and xg.get((2, "u"), 0) and mg_all.get((2, "s"), 0) and not xg.get((2, "s"), 0):
                rows.append((addr, src, "global-sign", 1, f"x64 has movzx word global x{xg[(2,'u')]}, no movsx; mips has lh x{mg_all[(2,'s')]}", "lh", "movzx word [rip+...]"))
        # signedness of comparisons: compare counts of signed vs unsigned conditions
        mc = Counter(mips_cmp_classes(code, LOAD + addr))
        xc = Counter(c[0] for c in x86_cmp_classes(xt, 0))
        ms, mu, xs, xu = mc["s"], mc["u"], xc["s"], xc["u"]
        opposite = (ms > 0 and mu == 0 and xs == 0 and xu > 0) or (mu > 0 and ms == 0 and xu == 0 and xs > 0)
        if opposite:
            cert = 2 if abs((ms+mu) - (xs+xu)) <= 1 else 3
            rows.append((addr, src, "cmp-sign", cert, f"mips signed={ms} unsigned={mu} x64 signed={xs} unsigned={xu}", "slt/sltu", "setl/jl vs setb/jb"))
    out = Path(args.out); out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w") as f:
        f.write("address\tsource\tclass\tcertainty\tevidence\tmips\tx64\n")
        for r in rows:
            f.write("\t".join(str(x) for x in r) + "\n")
    print(f"hits={len(rows)} out={out} stats={dict(stats)}")
    print("by class:", Counter(r[2] for r in rows))

if __name__ == "__main__":
    main()
