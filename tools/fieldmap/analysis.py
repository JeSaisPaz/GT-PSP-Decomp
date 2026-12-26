"""Collection and field-map aggregation from EBOOT disassembly + existing class headers."""
import functools
import json
import re
import struct
import subprocess
from pathlib import Path

try:
    import capstone
except ImportError:
    capstone = None

ROOT = Path(__file__).resolve().parents[2]
LOAD = 0x08804000
EBOOT = ROOT / 'build/EBOOT.dec.BIN'
FUNCS_JSONL = ROOT / 'decomp/functions.jsonl'
AMT911_MAP = ROOT / 'config/amt911_map.jsonl'
DECOMP_C = ROOT / 'decomp/c'

# Engine-class -> (argument-0 struct type, readable parameter name).
BUILTIN_ENGINE = {
    'Calendar': ('CalendarData', 'data'),
    'RaceOperator': ('RaceOperatorHandle', 'h'),
    'Organizer': ('OrganizerHandle', 'h'),
    'RaceParameter': ('RaceParameterHandle', 'h'),
}

LOAD_INFO = {
    'lb': (1, True, False), 'lbu': (1, False, False),
    'lh': (2, True, False), 'lhu': (2, False, False),
    'lw': (4, None, False), 'll': (4, None, False),
    'lwl': (4, None, False), 'lwr': (4, None, False),
    'lwc1': (4, None, True), 'ldc1': (8, None, True),
    'l.s': (4, None, True), 'lv.s': (16, None, True), 'lv.q': (16, None, True),
    'ld': (8, None, False),
}
STORE_INFO = {
    'sb': (1, False, False), 'sh': (2, False, False),
    'sw': (4, None, False), 'sc': (4, None, False),
    'swl': (4, None, False), 'swr': (4, None, False),
    'swc1': (4, None, True), 'sdc1': (8, None, True),
    's.s': (4, None, True), 'sv.s': (16, None, True), 'sv.q': (16, None, True),
    'sd': (8, None, False),
}
CALLER_SAVED = {'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
                't8', 't9', 'v0', 'v1', 'ra', 'at'}


def load_elf_segments(path=EBOOT):
    d = Path(path).read_bytes()
    phoff, phentsize, phnum = struct.unpack_from('<I', d, 0x1C)[0], struct.unpack_from('<H', d, 0x2A)[0], struct.unpack_from('<H', d, 0x2C)[0]
    segs = []
    for i in range(phnum):
        p = struct.unpack_from('<8I', d, phoff + i * phentsize)
        if p[0] == 1 and p[4] > 0:
            segs.append((p[2], p[1], p[4]))
    return d, segs


class EbootImage:
    def __init__(self, path=EBOOT):
        self.data, self.segs = load_elf_segments(path)

    def bytes_at(self, va, size):
        for vaddr, off, filesz in self.segs:
            if vaddr <= va and va + size <= vaddr + filesz:
                start = off + (va - vaddr)
                return self.data[start:start + size]
        return None


@functools.lru_cache(maxsize=1)
def load_functions():
    out = {}
    for line in FUNCS_JSONL.open():
        d = json.loads(line)
        out[int(d['addr'], 16)] = d
    return out


@functools.lru_cache(maxsize=1)
def load_amt_map():
    out = {}
    for line in AMT911_MAP.open():
        d = json.loads(line)
        out[int(d['addr'], 16)] = d
    return out


def function_class(mapent, filename):
    if mapent and mapent.get('their_name') and '::' in mapent['their_name']:
        return mapent['their_name'].split('::', 1)[0]
    base = Path(filename).stem if filename else ''
    table = [
        ('mrace_parameter_', 'MRaceParameter'), ('mrace_operator_', 'MRaceOperator'),
        ('mcalendar_', 'MCalendar'), ('morganizer_', 'MOrganizer'),
        ('race_parameter_', 'RaceParameter'), ('race_operator_', 'RaceOperator'),
        ('calendar_', 'Calendar'), ('organizer_', 'Organizer'),
    ]
    for pref, cls in table:
        if base.startswith(pref):
            return cls
    if mapent and mapent.get('their_file'):
        stem = Path(mapent['their_file']).stem.lower()
        for key, cls in [('race_parameter', 'RaceParameter'), ('race_operator', 'RaceOperator'),
                         ('organizer', 'Organizer'), ('calendar', 'Calendar')]:
            if key in stem:
                return cls
    return None


def engine_arg0(class_name, db):
    if class_name in BUILTIN_ENGINE:
        t, nm = BUILTIN_ENGINE[class_name]
        if db.get(t):
            return t, nm
    if not class_name or class_name.startswith('M'):
        return None
    if db.get(class_name + 'Handle'):
        return class_name + 'Handle', 'h'
    if db.get(class_name + 'Data'):
        return class_name + 'Data', 'data'
    if db.get(class_name):
        return class_name, 'obj'
    return None


class Val:
    __slots__ = ('kind', 'typ', 'path', 'off', 'root', 'idx', 'expr', 'stride', 'value', 'slot')

    def __init__(self, kind, **kw):
        self.kind = kind
        for k in self.__slots__:
            if k == 'kind':
                continue
            setattr(self, k, kw.get(k))
        if self.path is None:
            self.path = []
        if self.idx is None:
            self.idx = []

    def clone(self, **kw):
        n = Val(self.kind, typ=self.typ, path=list(self.path), off=self.off, root=self.root,
                idx=list(self.idx), expr=self.expr, stride=self.stride, value=self.value, slot=self.slot)
        for k, v in kw.items():
            setattr(n, k, v)
        return n

    def label(self):
        if self.kind == 'ptr':
            parts = [self.root or ('arg?' + str(self.typ))]
            for p in self.path:
                if isinstance(p, int):
                    parts[-1] += '[%d]' % p
                else:
                    parts.append(str(p))
            return '.'.join(parts)
        if self.kind == 'stack':
            return 'stack[%s]' % self.slot
        if self.kind == 'const':
            return str(self.value)
        if self.kind == 'scaled':
            return '%s*%s' % (self.expr, self.stride)
        if self.kind == 'scalar':
            return self.expr or 'scalar'
        return 'unknown'


def ptr(base_type, root='arg0', path=None, off=0, idx=None):
    return Val('ptr', typ=base_type, root=root, path=path or [], off=off, idx=idx or [])


def _reg(ins, op):
    if op.type == capstone.mips.MIPS_OP_REG:
        return ins.reg_name(op.reg).lstrip('$')
    return None


def _type_from_access(width, signed, is_float):
    if is_float:
        return 'float' if width == 4 else 'double' if width == 8 else 'float'
    if width == 1:
        return 's8' if signed is True else 'u8'
    if width == 2:
        return 's16' if signed is True else 'u16'
    if width == 4:
        return 's32' if signed is True else 'u32'
    if width == 8:
        return 's64' if signed is True else 'u64'
    return 'u8[%d]' % width


class FunctionDisasm:
    def __init__(self, addr, size, image, db):
        self.addr = addr
        self.size = size
        self.image = image
        self.db = db
        self.records = []
        self.cast_helpers = set()

    def analyze(self, class_name, script_cls, mapent, param_types=None):
        if capstone is None:
            raise RuntimeError('capstone is required for fieldmap collect')
        code = self.image.bytes_at(self.addr, self.size)
        if code is None:
            return []
        md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_LITTLE_ENDIAN | capstone.CS_MODE_MIPS32)
        md.detail = True
        instrs = list(md.disasm(code, self.addr))
        if not instrs:
            return []
        addr_to_idx = {ins.address: i for i, ins in enumerate(instrs)}
        def is_cf(m):
            return m in ('j', 'jr', 'jal', 'jalr') or m.startswith('b') or m.startswith('bal')
        # basic block leaders
        leaders = {instrs[0].address}
        for i, ins in enumerate(instrs):
            if is_cf(ins.mnemonic):
                tgt = None
                if ins.mnemonic in ('j', 'jal'):
                    if ins.operands and ins.operands[0].type == capstone.mips.MIPS_OP_IMM:
                        tgt = ins.operands[0].imm
                elif ins.operands and ins.operands[-1].type == capstone.mips.MIPS_OP_IMM:
                    tgt = ins.operands[-1].imm
                if tgt is not None and self.addr <= tgt < self.addr + self.size:
                    leaders.add(tgt)
                # instruction after delay slot is a leader too
                if i + 2 < len(instrs):
                    leaders.add(instrs[i + 2].address)
        blocks = {}
        for lead in sorted(leaders):
            if lead not in addr_to_idx:
                continue
            idx = addr_to_idx[lead]
            block = []
            control = None
            while idx < len(instrs):
                ins = instrs[idx]
                block.append(ins)
                idx += 1
                if is_cf(ins.mnemonic):
                    control = ins
                    if idx < len(instrs):
                        block.append(instrs[idx])
                        idx += 1
                    break
            next_addr = instrs[idx].address if idx < len(instrs) else None
            blocks[lead] = (block, control, next_addr)
        # initial state
        regs = {}
        eng = engine_arg0(class_name, self.db)
        if param_types and 0 in param_types:
            regs['a0'] = ptr(param_types[0], root='arg0')
        elif eng:
            typ, _nm = eng
            regs['a0'] = ptr(typ, root='arg0')
        else:
            regs['a0'] = Val('unknown')
        for r in ['t0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8', 't9',
                  'v0', 'v1', 'at', 'ra', 's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7']:
            regs[r] = Val('unknown')
        for i, r in enumerate(['a0', 'a1', 'a2', 'a3']):
            if r not in regs:
                if param_types and i in param_types:
                    regs[r] = ptr(param_types[i], root='arg%d' % i)
                else:
                    regs[r] = Val('scalar', expr='arg%d' % i)
        regs['sp'] = Val('spbase', value=0)
        regs['fp'] = Val('unknown')
        regs['zero'] = Val('const', value=0)
        init_state = {'regs': regs, 'stack': {}, 'call_out': None, 'first_cast': True}
        self.regs = regs
        self.stack = init_state['stack']

        def clone_val(v):
            return v.clone() if v is not None else Val('unknown')
        def clone_state(st):
            return {'regs': {k: clone_val(v) for k, v in st['regs'].items()},
                    'stack': {k: clone_val(v) for k, v in st['stack'].items()},
                    'call_out': st['call_out'], 'first_cast': st['first_cast']}
        def vkey(v):
            if v is None:
                return ('none',)
            if v.kind == 'ptr':
                return ('ptr', v.typ, v.root, tuple(v.path), v.off, tuple((e, s) for e, s in v.idx))
            if v.kind == 'scalar':
                return ('scalar', v.expr)
            if v.kind == 'const':
                return ('const', v.value)
            if v.kind == 'spbase':
                return ('spbase', v.value)
            if v.kind == 'stack':
                return ('stack', v.slot)
            if v.kind == 'scaled':
                return ('scaled', v.expr, v.stride)
            return ('unknown',)
        def merge_val(a, b):
            if a is None:
                return b.clone() if b is not None else Val('unknown')
            if b is None:
                return a.clone()
            if vkey(a) == vkey(b):
                return a.clone()
            if a.kind == 'ptr' and b.kind == 'ptr' and a.typ == b.typ and a.root == b.root and a.path == b.path:
                # Loop pointer advance: keep the entry offset/indices.
                return a.clone()
            if a.kind == 'spbase' and b.kind == 'spbase':
                return a.clone()
            if a.kind in ('scalar', 'unknown', 'const') and b.kind in ('scalar', 'unknown', 'const'):
                # keep an identity only when both agree; else unknown scalar
                return Val('scalar', expr=a.expr if a.kind == 'scalar' and b.kind == 'scalar' and a.expr == b.expr else None)
            return Val('unknown')
        def merge_state(a, b):
            regs2 = {}
            for r in set(a['regs']) | set(b['regs']):
                regs2[r] = merge_val(a['regs'].get(r), b['regs'].get(r))
            stack2 = {}
            for sl in set(a['stack']) | set(b['stack']):
                stack2[sl] = merge_val(a['stack'].get(sl), b['stack'].get(sl))
            return {'regs': regs2, 'stack': stack2,
                    'call_out': a['call_out'] if a['call_out'] == b['call_out'] else None,
                    'first_cast': a['first_cast'] and b['first_cast']}
        def state_changed(a, b):
            if set(a['regs']) != set(b['regs']):
                return True
            for r in a['regs']:
                if vkey(a['regs'][r]) != vkey(b['regs'].get(r)):
                    return True
            if set(a['stack']) != set(b['stack']):
                return True
            for sl in a['stack']:
                if vkey(a['stack'][sl]) != vkey(b['stack'].get(sl)):
                    return True
            return a['call_out'] != b['call_out'] or a['first_cast'] != b['first_cast']

        def finalize_call(pending, st, regs2, stack2):
            a0 = regs2.get('a0')
            a1 = regs2.get('a1')
            target = None
            if pending.mnemonic == 'jal' and pending.operands:
                target = pending.operands[0].imm
            call_out_slot = None
            if a0 is not None and a0.kind == 'spbase':
                call_out_slot = a0.value
            elif a0 is not None and a0.kind == 'stack':
                call_out_slot = a0.slot
            if call_out_slot is not None:
                self_is_arg1 = (a1 is not None and a1.kind == 'scalar' and a1.expr == 'arg1')
                if target in self.cast_helpers and st['first_cast'] and script_cls and self_is_arg1:
                    st['call_out'] = call_out_slot
                    self._call_out_slot = call_out_slot
                    st['first_cast'] = False
                else:
                    stack2.pop(call_out_slot, None)
                    self._call_out_slot = None
            else:
                st['call_out'] = None
                self._call_out_slot = None
            for r in CALLER_SAVED:
                regs2[r] = Val('unknown')

        def control_succs(control, next_addr):
            if control is None:
                return [next_addr] if next_addr is not None else []
            m = control.mnemonic
            tgt = None
            if m in ('j', 'jal'):
                if control.operands and control.operands[0].type == capstone.mips.MIPS_OP_IMM:
                    tgt = control.operands[0].imm
            elif m == 'jr' or m == 'jalr':
                tgt = None
            else:
                if len(control.operands) >= 1 and control.operands[-1].type == capstone.mips.MIPS_OP_IMM:
                    tgt = control.operands[-1].imm
            in_range = lambda x: x is not None and self.addr <= x < self.addr + self.size
            if m == 'jr':
                rs = None
                if control.operands and control.operands[0].type == capstone.mips.MIPS_OP_REG:
                    rs = control.reg_name(control.operands[0].reg).lstrip('$')
                return [] if rs == 'ra' else []
            if m == 'jal' or m == 'jalr':
                return [next_addr] if next_addr is not None else []
            if m == 'j':
                return [tgt] if in_range(tgt) else []
            if m in ('b', 'bal'):
                return [tgt] if in_range(tgt) else []
            out = []
            if in_range(tgt):
                out.append(tgt)
            if next_addr is not None:
                out.append(next_addr)
            return out

        in_states = {instrs[0].address: init_state}
        work = [instrs[0].address]
        visits = {}
        while work:
            lead = work.pop(0)
            if lead not in blocks:
                continue
            visits[lead] = visits.get(lead, 0) + 1
            if visits[lead] > 6:
                continue
            st = clone_state(in_states[lead])
            regs2 = st['regs']
            stack2 = st['stack']
            self.regs = regs2
            self.stack = stack2
            self._call_out_slot = st['call_out']
            block, control, next_addr = blocks[lead]
            pending = None
            for ins in block:
                try:
                    self._one(ins, regs2, stack2, script_cls)
                except Exception as _e:
                    self._err = getattr(self,'_err',None) or repr(_e)
                if pending is not None:
                    finalize_call(pending, st, regs2, stack2)
                    pending = None
                if ins.mnemonic in ('jal', 'jalr'):
                    pending = ins
            st['call_out'] = self._call_out_slot
            if pending is not None:
                finalize_call(pending, st, regs2, stack2)
                pending = None
            for succ in control_succs(control, next_addr):
                if succ not in blocks:
                    continue
                if succ not in in_states:
                    in_states[succ] = st
                    work.append(succ)
                else:
                    merged = merge_state(in_states[succ], st)
                    if state_changed(merged, in_states[succ]):
                        in_states[succ] = merged
                        work.append(succ)
        # dedupe records
        seen = set()
        out = []
        for r in self.records:
            key = (r['fn'], r['type'], tuple(r['path']), r['base'], r['offset'], r['width'],
                   r['signed'], r['float'], r['op'], r['field'], r['status'])
            if key not in seen:
                seen.add(key)
                out.append(r)
        return out

    def record(self, typ, base_label, path, off, field, width, signed, is_float, op, status='existing', existing=None):
        self.records.append({
            'fn': getattr(self, 'fn_name', ''),
            'addr': '0x%08x' % self.addr,
            'class': getattr(self, 'class_name', None),
            'type': typ,
            'base': base_label,
            'path': path,
            'offset': off,
            'width': width,
            'signed': signed,
            'float': is_float,
            'op': op,
            'field': existing,
            'status': status,
        })

    def _access(self, base, disp, width, signed, is_float, op, dest_reg=None, regs=None):
        typ = base.typ
        path = list(base.path)
        total = (base.off or 0) + disp
        idxs = list(base.idx)
        if base.root is None or typ is None:
            return None
        st = self.db.get(typ)
        # Resolve access in the element struct; keep dynamic indices in label/path.
        loc = self.db.locate(typ, total, width) if st else None
        existing = None
        status = 'placeholder'
        field_obj = None
        if loc is not None:
            field_obj, sub = loc
            existing = field_obj.name
            fsize = field_obj.size
            # exact field or span
            if sub is None:
                if field_obj.kind == 'scalar':
                    if width != fsize:
                        status = 'conflict'
                    else:
                        status = 'existing'
                elif field_obj.kind == 'ptr':
                    if width != 4:
                        status = 'conflict'
                    else:
                        status = 'existing'
                elif field_obj.kind == 'array':
                    if fsize == width and field_obj.elem_size == width:
                        status = 'existing'
                    elif width <= fsize:
                        # access through an array/array element
                        status = 'existing_array'
                    else:
                        status = 'conflict'
                else:
                    status = 'existing'
            else:
                sk = sub['kind']
                if sk == 'array_scalar':
                    if width == sub['elem_size']:
                        status = 'existing_array_elem'
                    else:
                        status = 'conflict'
                elif sk == 'array_struct':
                    status = 'existing_array_elem'
                elif sk == 'array_byte':
                    # byte access inside a scalar array; likely sub-word accessor
                    status = 'existing_array_span' if width <= sub['elem_size'] else 'conflict'
                elif sk == 'nested_struct':
                    status = 'existing_nested'
                    existing = field_obj.name
        else:
            # maybe inside padding or gap
            if st:
                for f in st.fields:
                    if f.off <= total < f.end:
                        field_obj = f
                        existing = None
                        status = 'placeholder' if f.is_padding else 'existing_array_span'
                        break
            if field_obj is None:
                status = 'placeholder'
        # Index-expanded path for records
        rec_path = [p for p in path]
        for (expr, stride) in idxs:
            rec_path.append('%s*0x%x' % (expr, stride))
        self.record(typ, base.label(), rec_path, total, existing,
                    width, signed, is_float, op, status, existing)
        # propagate pointer result on load
        if op == 'load' and dest_reg is not None and st and loc is not None:
            f = field_obj
            if f.kind == 'ptr' and f.ptr_target and not idxs:
                regs[dest_reg] = ptr(f.ptr_target, root=base.root, path=path + [f.name], off=0)
                return regs[dest_reg]
            if f.kind == 'array' and f.ptr_target:
                regs[dest_reg] = ptr(f.ptr_target, root=base.root, path=path + [f.name], off=0)
                return regs[dest_reg]
        if op == 'load' and dest_reg is not None:
            regs[dest_reg] = Val('unknown')
        return None

    def _one(self, ins, regs, stack, script_cls):
        m = ins.mnemonic
        ops = ins.operands
        # loads/stores first
        if m in LOAD_INFO:
            width, signed, isf = LOAD_INFO[m]
            rd = _reg(ins, ops[0])
            mem = ops[1]
            if mem.type != capstone.mips.MIPS_OP_MEM:
                regs[rd] = Val('unknown'); return
            base_name = ins.reg_name(mem.mem.base).lstrip('$') if mem.mem.base else ''
            disp = mem.mem.disp if mem.mem.disp is not None else 0
            base = regs.get(base_name, Val('unknown'))
            if base.kind == 'spbase':
                slot = base.value + disp
                if slot == getattr(self, '_call_out_slot', None) and script_cls:
                    v = ptr(script_cls, root='arg1', path=[])
                    regs[rd] = v
                    stack[slot] = v
                    self._call_out_slot = None
                elif slot in stack:
                    regs[rd] = stack[slot]
                else:
                    regs[rd] = Val('unknown')
                return
            if base.kind == 'ptr':
                if m in ('lwc1', 'ldc1', 'l.s', 'lv.s', 'lv.q'):
                    # load into float reg; mark unknown for int registers
                    pass
                res = self._access(base, disp, width, signed, isf, 'load', dest_reg=rd, regs=regs)
                if res is None:
                    regs[rd] = Val('unknown')
                return
            regs[rd] = Val('unknown')
            return
        if m in STORE_INFO:
            width, signed, isf = STORE_INFO[m]
            src = _reg(ins, ops[0])
            mem = ops[1]
            if mem.type != capstone.mips.MIPS_OP_MEM:
                return
            base_name = ins.reg_name(mem.mem.base).lstrip('$') if mem.mem.base else ''
            disp = mem.mem.disp if mem.mem.disp is not None else 0
            base = regs.get(base_name, Val('unknown'))
            if base.kind == 'spbase':
                slot = base.value + disp
                stack[slot] = regs.get(src, Val('unknown'))
                return
            if base.kind == 'ptr':
                self._access(base, disp, width, signed, isf, 'store', dest_reg=None, regs=regs)
            return
        # simple register ops
        if m in ('move',):
            rd, rs = _reg(ins, ops[0]), _reg(ins, ops[1])
            regs[rd] = regs.get(rs, Val('unknown'))
            return
        if m in ('li',):
            rd = _reg(ins, ops[0])
            regs[rd] = Val('const', value=ops[1].imm)
            return
        if m in ('lui',):
            rd = _reg(ins, ops[0])
            regs[rd] = Val('const', value=(ops[1].imm & 0xffff) << 16)
            return
        if m in ('addiu', 'addi'):
            rd, rs = _reg(ins, ops[0]), _reg(ins, ops[1])
            imm = ops[2].imm
            v = regs.get(rs, Val('unknown'))
            if v.kind == 'ptr':
                noff = (v.off or 0) + imm
                st = self.db.get(v.typ)
                if st and st.size:
                    if noff >= st.size or noff < 0 or abs(imm) >= st.size:
                        noff = noff % st.size
                regs[rd] = v.clone(off=noff)
            elif v.kind == 'spbase':
                regs[rd] = Val('spbase', value=v.value + imm)
            elif v.kind == 'stack':
                regs[rd] = Val('stack', slot=v.slot + imm)
            elif v.kind == 'const':
                regs[rd] = Val('const', value=v.value + imm)
            else:
                regs[rd] = Val('unknown')
            if rd == 'sp' and v.kind == 'spbase':
                regs['sp'] = Val('spbase', value=v.value + imm)
            return
        if m in ('addu', 'add', 'subu', 'sub'):
            rd, rs, rt = _reg(ins, ops[0]), _reg(ins, ops[1]), _reg(ins, ops[2])
            a, b = regs.get(rs, Val('unknown')), regs.get(rt, Val('unknown'))
            sign = 1 if m in ('addu', 'add') else -1
            if a.kind == 'const':
                a, b = b, a
                if a.kind == 'const':
                    # both const
                    regs[rd] = Val('const', value=(a.value if rs == rd else 0))
            a, b = regs.get(rs, Val('unknown')), regs.get(rt, Val('unknown'))
            if a.kind == 'ptr' and b.kind == 'const':
                noff = (a.off or 0) + sign * b.value
                st = self.db.get(a.typ)
                if st and st.size and (noff >= st.size or noff < 0 or abs(b.value) >= st.size):
                    noff = noff % st.size
                regs[rd] = a.clone(off=noff)
            elif a.kind == 'const' and b.kind == 'ptr':
                noff = (b.off or 0) + sign * a.value
                st = self.db.get(b.typ)
                if st and st.size and (noff >= st.size or noff < 0 or abs(a.value) >= st.size):
                    noff = noff % st.size
                regs[rd] = b.clone(off=noff)
            elif a.kind == 'const' and b.kind == 'const':
                regs[rd] = Val('const', value=a.value + sign * b.value)
            elif a.kind == 'ptr' and b.kind == 'scaled':
                regs[rd] = a.clone(idx=a.idx + [(b.expr, b.stride * sign)])
            elif a.kind == 'ptr' and b.kind == 'scalar':
                regs[rd] = a.clone(idx=a.idx + [(b.expr or 'idx', 1 * sign)])
            elif (rs == rt) and a.kind == 'ptr':
                # double offset
                regs[rd] = a.clone(off=(a.off or 0) + sign * (a.off or 0))
            elif b.kind == 'ptr':
                regs[rd] = b.clone(off=(b.off or 0) + sign * 0)
            else:
                # preserve simple expression identity for index registers
                if rs == 'zero':
                    regs[rd] = b
                elif rt == 'zero':
                    regs[rd] = a
                else:
                    regs[rd] = Val('unknown')
            return
        if m in ('or', 'xor'):
            rd, rs, rt = _reg(ins, ops[0]), _reg(ins, ops[1]), _reg(ins, ops[2])
            a, b = regs.get(rs, Val('unknown')), regs.get(rt, Val('unknown'))
            if a.kind == 'const' and b.kind == 'const':
                if m == 'or':
                    regs[rd] = Val('const', value=a.value | b.value)
                else:
                    regs[rd] = Val('const', value=a.value ^ b.value)
            elif rt == 'zero':
                regs[rd] = a
            elif rs == 'zero':
                regs[rd] = b
            else:
                regs[rd] = Val('unknown')
            return
        if m in ('sll',):
            rd, rt = _reg(ins, ops[0]), _reg(ins, ops[1])
            sh = ops[2].imm
            b = regs.get(rt, Val('unknown'))
            if b.kind == 'const':
                regs[rd] = Val('const', value=(b.value << sh) & 0xffffffff)
            elif b.kind == 'scaled':
                regs[rd] = Val('scaled', expr=b.expr, stride=b.stride << sh)
            elif b.kind == 'scalar':
                regs[rd] = Val('scaled', expr=b.expr or 'idx', stride=1 << sh)
            elif b.kind == 'ptr':
                regs[rd] = b
            else:
                regs[rd] = Val('unknown')
            return
        if m in ('srl', 'sra'):
            rd, rt = _reg(ins, ops[0]), _reg(ins, ops[1])
            sh = ops[2].imm
            b = regs.get(rt, Val('unknown'))
            if b.kind == 'const':
                regs[rd] = Val('const', value=b.value >> sh)
            else:
                regs[rd] = Val('unknown')
            return
        if m in ('mult', 'multu'):
            rs, rt = _reg(ins, ops[0]), _reg(ins, ops[1])
            a, b = regs.get(rs, Val('unknown')), regs.get(rt, Val('unknown'))
            if a.kind == 'const' and b.kind == 'const':
                self._hilo = Val('const', value=a.value * b.value)
            elif a.kind == 'scalar' and b.kind == 'const':
                self._hilo = Val('scaled', expr=a.expr or 'idx', stride=b.value)
            elif b.kind == 'scalar' and a.kind == 'const':
                self._hilo = Val('scaled', expr=b.expr or 'idx', stride=a.value)
            elif a.kind == 'scaled' and b.kind == 'const':
                self._hilo = Val('scaled', expr=a.expr, stride=a.stride * b.value)
            elif b.kind == 'scaled' and a.kind == 'const':
                self._hilo = Val('scaled', expr=b.expr, stride=b.stride * a.value)
            else:
                self._hilo = Val('unknown')
            return
        if m in ('mflo', 'mfhi'):
            rd = _reg(ins, ops[0])
            if m == 'mflo':
                regs[rd] = getattr(self, '_hilo', Val('unknown'))
            else:
                regs[rd] = Val('unknown')
            return
        if m in ('sltu', 'sltiu', 'slt', 'slti', 'negu', 'neg', 'seb', 'seh', 'wsbh', 'clz', 'movz', 'movn'):
            rd = _reg(ins, ops[0])
            if m in ('movz', 'movn'):
                rs = _reg(ins, ops[1]); rt = _reg(ins, ops[2])
                regs[rd] = regs.get(rs, Val('unknown'))
            else:
                regs[rd] = Val('unknown')
            return
        if m in ('mfc1', 'mfhi', 'mflo'):
            rd = _reg(ins, ops[0]); regs[rd] = Val('unknown'); return
        if m in ('mtc1', 'mthi', 'mtlo', 'ctc1', 'cfc1', 'mtv', 'mfv', 'mtvc', 'mfvc', 'mtc0', 'mfc0'):
            # delays / special
            if m in ('mfv', 'mfvc'):
                regs[_reg(ins, ops[0])] = Val('unknown')
            return
        if m in ('jal', 'jalr'):
            # finalized after delay slot
            return
        if m in ('j', 'jr', 'b', 'beq', 'bne', 'beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez',
                 'beql', 'bnel', 'beqzl', 'bnezl', 'bgezal', 'bltzal', 'bal', 'bc1f', 'bc1t',
                 'bc1fl', 'bc1tl', 'bvf', 'bvt', 'bvfl', 'bvtl', 'c.lt.s', 'c.le.s', 'c.eq.s',
                 'nop', 'sync', 'flush', 'break', 'syscall'):
            return
        if m.startswith(('add.s', 'sub.s', 'mul.s', 'div.s', 'mov.s', 'neg.s', 'abs.s',
                         'sqrt.s', 'cvt.', 'trunc.', 'round.', 'ceil.', 'floor.', 'lv', 'sv')):
            dst = _reg(ins, ops[0]) if ops else None
            if dst and dst not in ('v0',):
                regs[dst] = Val('unknown')
            return
        # default: if mnemonic writes a first register operand, mark unknown
        if ops and ops[0].type == capstone.mips.MIPS_OP_REG:
            rd = _reg(ins, ops[0])
            if rd in regs and rd not in ('zero', 'sp', 'fp', 'gp') and m not in (
                    'sw', 'sb', 'sh', 'swc1', 'sdc1', 'swl', 'swr', 'sc', 's.s', 'sv.s', 'sv.q', 'sd',
                    'beq', 'bne', 'bge', 'bgt', 'ble', 'blt', 'beqz', 'bnez', 'blez', 'bgtz',
                    'bltz', 'bgez', 'beql', 'bnel', 'beqzl', 'bnezl', 'bgezal', 'bltzal'):
                regs[rd] = Val('unknown')


# ---- record/field-map aggregation ----

def access_type_from_record(rec):
    if rec['float']:
        return 'float' if rec['width'] == 4 else 'double'
    if rec['width'] == 1:
        return 's8' if rec['signed'] is True else 'u8'
    if rec['width'] == 2:
        return 's16' if rec['signed'] is True else 'u16'
    if rec['width'] == 4:
        return 's32' if rec['signed'] is True else 'u32'
    if rec['width'] == 8:
        return 's64' if rec['signed'] is True else 'u64'
    return 'u8'


def read_cast_hints(src_path):
    """Map constant offsets to types from mechanical/decomp raw casts."""
    hints = {}
    if not src_path or not Path(src_path).exists():
        return hints
    text = Path(src_path).read_text(errors='ignore')
    for m in re.finditer(r'\*\(\s*([A-Za-z0-9_]+)\s*\*\s*\)\s*\(\s*uintptr_t\s*\)\s*\(([^;\n]*?)\)', text):
        typ = m.group(1)
        expr = m.group(2)
        om = re.search(r'\+\s*(0x[0-9a-fA-F]+|\d+)\s*$', expr)
        if om:
            off = int(om.group(1), 16) if om.group(1).lower().startswith('0x') else int(om.group(1), 10)
            hints.setdefault(off, typ)
    if not hints:
        # Ghidra decomp forms: *(char *)(base + 0xNN)
        for m in re.finditer(r'\*\(\s*([A-Za-z0-9_ ]+?)\s*\*\s*\)\s*\(([^;\n]*?)\)', text):
            typ = m.group(1).strip().replace(' ', '')
            expr = m.group(2)
            om = re.search(r'\+\s*(0x[0-9a-fA-F]+|\d+)\s*$', expr)
            if not om:
                continue
            off = int(om.group(1), 16) if om.group(1).lower().startswith('0x') else int(om.group(1), 10)
            mp = {'char': 's8', 'uchar': 'u8', 'short': 's16', 'ushort': 'u16',
                  'int': 's32', 'uint': 'u32', 'undefined1': 'u8', 'undefined2': 'u16',
                  'undefined4': 'u32', 'undefined8': 'u64', 'float': 'float', 'double': 'double'}
            hints.setdefault(off, mp.get(typ, typ))
    return hints


def collect(folder=None, addresses=None, out_dir=ROOT / 'work/fieldmap', source_files=None):
    from headers import HeaderDB
    extra = []
    if folder:
        hdr = ROOT / 'rewrite' / folder / (folder + '.h')
        if hdr.exists():
            extra.append(hdr)
    db = HeaderDB(extra_files=extra)
    funcs = load_functions()
    amt = load_amt_map()
    image = EbootImage()
    if addresses:
        addrs = [int(a, 16) if isinstance(a, str) else int(a) for a in addresses]
    else:
        addrs = []
        source_map = {}
        for f in sorted((ROOT / 'rewrite' / folder).glob('*.c')):
            text = f.read_text(errors='ignore')
            m = re.search(r'EBOOT\s+(?:0x)?([0-9a-fA-F]+)', text)
            if m:
                a = int(m.group(1), 16)
                addrs.append(a)
                source_map.setdefault(a, str(f))
    cast_helpers = set()
    for a, ent in amt.items():
        if ent.get('their_file') and 'as_class.cpp' in ent['their_file']:
            cast_helpers.add(a)
    if folder and source_files is None:
        source_files = source_map
    records = []
    funcs_out = []
    for addr in sorted(set(addrs)):
        fmeta = funcs.get(addr)
        if not fmeta:
            continue
        mapent = amt.get(addr)
        # corresponding rewrite file name
        src = None
        if source_files:
            src = source_files.get(addr)
        if src is None and folder and (ROOT / 'rewrite' / folder).exists():
            for f in (ROOT / 'rewrite' / folder).glob('*.c'):
                mm = re.search(r'EBOOT\s+(?:0x)?([0-9a-fA-F]+)', f.read_text(errors='ignore'))
                if mm and int(mm.group(1), 16) == addr:
                    src = str(f); break
        fname = Path(src).stem if src else fmeta.get('name', '')
        cls = function_class(mapent, src or fmeta.get('name', ''))
        script_cls = cls if (cls and cls.startswith('M') and db.get(cls)) else None
        fd = FunctionDisasm(addr, int(fmeta['size']), image, db)
        fd.fn_name = fname
        fd.class_name = cls
        fd.cast_helpers = cast_helpers
        param_types = {}
        if src:
            try:
                from cparse import parse_function_source, norm_type
                _pro, _ret, _nm, params, _stmts = parse_function_source(Path(src).read_text(errors='ignore'))
                for i, (ctype, _pn) in enumerate(params[:4]):
                    t = norm_type(ctype)
                    while t.startswith('const'):
                        t = t[5:]
                    if t.endswith('*'):
                        base = t[:-1]
                        if db.get(base):
                            param_types[i] = base
            except Exception:
                param_types = {}
        try:
            recs = fd.analyze(cls, script_cls, mapent, param_types)
        except Exception as e:
            funcs_out.append({'addr': '0x%08x' % addr, 'name': fname, 'class': cls, 'error': str(e)})
            continue
        # refine placeholder/conflict types using source cast hints later per record? attach hint map
        hints = read_cast_hints(src) if src else {}
        for r in recs:
            r['source'] = str(src) if src else fmeta.get('c_file')
            r['cast_hint'] = hints.get(r['offset'])
        records.extend(recs)
        funcs_out.append({'addr': '0x%08x' % addr, 'name': fname, 'class': cls,
                          'typed_function': bool(engine_arg0(cls, db)),
                          'accesses': len(recs)})
    # aggregate
    types = {}
    def bucket(tname):
        if tname not in types:
            st = db.get(tname)
            entry = {
                'name': tname,
                'header': db.field_owner.get(tname),
                'size': ('0x%x' % st.size) if st else None,
                'fields': {},
                'placeholders': [],
                'conflicts': [],
            }
            if st:
                for f in st.fields:
                    if f.is_padding:
                        continue
                    entry['fields']['0x%x' % f.off] = {
                        'name': f.name, 'type': f.ctype, 'size': '0x%x' % f.size,
                        'kind': f.kind, 'origin': 'existing', 'accesses': []}
            types[tname] = entry
        return types[tname]
    for r in records:
        t = r['type']
        if not t or not db.get(t):
            continue
        b = bucket(t)
        off = r['offset']
        if off < 0:
            continue
        key = '0x%x' % off
        st = db.get(t)
        loc = st.locate(off, r['width'])
        f = loc[0] if loc else None
        if f is not None and not f.is_padding:
            fkey = '0x%x' % f.off
            fe = b['fields'].get(fkey)
            if fe is not None:
                fe.setdefault('accesses', []).append({
                    'fn': r['fn'], 'addr': r['addr'], 'op': r['op'], 'width': r['width'],
                    'signed': r['signed'], 'float': r['float'], 'base': r['base'], 'path': r['path'],
                    'access_offset': key})
            # conflict when the field starts here and the width does not fit its element
            same_off = (off == f.off)
            width_conflict = False
            if same_off and f.kind in ('scalar', 'ptr', 'struct') and r['width'] != f.size:
                width_conflict = True
            if same_off and f.kind == 'array' and r['width'] != f.elem_size and r['width'] != f.size:
                sub_t = db.get(f.ptr_target) if f.ptr_target else None
                ok_sub = False
                if sub_t is not None:
                    for sf in sub_t.fields:
                        if sf.off == 0 and sf.size == r['width']:
                            ok_sub = True
                if not ok_sub:
                    width_conflict = True
            if width_conflict:
                b['conflicts'].append({
                    'offset': key, 'field': f.name, 'field_type': f.ctype, 'field_size': f.size,
                    'access_width': r['width'], 'access_type': access_type_from_record(r),
                    'reason': 'width', 'fn': r['fn'], 'addr': r['addr'], 'op': r['op']})
            continue
        if f is not None and not f.is_padding:
            continue
        # placeholder needed (gap or padding)
        exists_ph = next((p for p in b['placeholders'] if p['offset'] == key), None)
        typ = r.get('cast_hint') or access_type_from_record(r)
        # validate width vs type width
        safe_types = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'u64': 8, 's64': 8, 'float': 4, 'double': 8}
        tsize = safe_types.get(typ)
        if tsize != r['width']:
            if r['float'] and r['width'] == 4:
                typ = 'float'
            elif r['width'] == 1:
                typ = 's8' if r['signed'] is True else 'u8'
            elif r['width'] == 2:
                typ = 's16' if r['signed'] is True else 'u16'
            elif r['width'] == 4:
                typ = 's32' if r['signed'] is True else 'u32'
            elif r['width'] == 8:
                typ = 's64' if r['signed'] is True else 'u64'
            else:
                typ = 'u8[%d]' % r['width']
        if exists_ph:
            if exists_ph['type'] != typ and not (exists_ph['width'] == r['width']):
                b['conflicts'].append({
                    'offset': key, 'field': exists_ph['name'], 'field_type': exists_ph['type'],
                    'access_width': r['width'], 'access_type': typ, 'reason': 'placeholder_type',
                    'fn': r['fn'], 'addr': r['addr'], 'op': r['op']})
            exists_ph['accesses'].append({
                'fn': r['fn'], 'addr': r['addr'], 'op': r['op'], 'width': r['width'],
                'signed': r['signed'], 'float': r['float'], 'base': r['base'], 'path': r['path']})
        else:
            ph = {
                'offset': key, 'name': 'f_%x' % off, 'type': typ, 'width': r['width'],
                'origin': 'placeholder', 'in_padding': bool(f and f.is_padding),
                'padding_field': f.name if f and f.is_padding else None,
                'accesses': [{
                    'fn': r['fn'], 'addr': r['addr'], 'op': r['op'], 'width': r['width'],
                    'signed': r['signed'], 'float': r['float'], 'base': r['base'], 'path': r['path']}],
            }
            b['placeholders'].append(ph)
            b['fields'][key] = {'name': ph['name'], 'type': typ, 'size': '0x%x' % r['width'],
                                'kind': 'placeholder', 'origin': 'placeholder',
                                'accesses': ph['accesses']}
    # sort placeholders/conflicts
    for b in types.values():
        b['placeholders'].sort(key=lambda p: int(p['offset'], 16))
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    name = folder or ('addr_' + '_'.join('%x' % a for a in sorted(addrs)[:3]))
    fmap = {
        'folder': folder, 'functions': len(funcs_out),
        'records': len(records), 'types': types,
        'function_list': funcs_out,
    }
    (out_dir / (name + '.fields.json')).write_text(json.dumps(fmap, indent=2) + '\n')
    # raw records jsonl for debugging/tooling
    with (out_dir / (name + '.records.jsonl')).open('w') as fh:
        for r in records:
            fh.write(json.dumps(r) + '\n')
    snippet = emit_header_snippet(db, types, name)
    (out_dir / (name + '.fields.h')).write_text(snippet)
    return fmap


def _field_decl(f):
    if f.kind == 'ptr':
        tgt = f.ptr_target
        if tgt:
            t = tgt + ' *'
        elif f.base_ctype == 'void':
            t = 'void *'
        else:
            t = (f.base_ctype or 'void') + ' *'
        return '%s%s;' % (t, f.name)
    if f.kind == 'array':
        bt = f.base_ctype
        if f.ctype and f.ctype.endswith('*'):
            return '%s %s[%d];' % (f.ctype, f.name, f.arrlen)
        if bt == 'void':
            return 'void *%s[%d];' % (f.name, f.arrlen)
        return '%s %s[%d];' % (bt, f.name, f.arrlen)
    if f.kind == 'struct':
        return '%s %s;' % (f.base_ctype, f.name)
    return '%s %s;' % (f.ctype, f.name)


def _ordered_value(v):
    """Convert JSON ordered number for emit."""
    return int(v)


def emit_header_snippet(db, types, name):
    lines = []
    lines.append('/* Field-map header snippet for %s (generated by tools/fieldmap).' % name)
    lines.append(' * Merges fields already named in rewrite/include/types headers with')
    lines.append(' * placeholder f_<offset> fields collected from the original EBOOT code.')
    lines.append(' * Guest 32-bit layout; offsets/size asserted on the 32-bit target.')
    lines.append(' */')
    lines.append('#ifndef GT_FIELDMAP_%s_FIELDS_H' % re.sub(r'\W', '_', name).upper())
    lines.append('#define GT_FIELDMAP_%s_FIELDS_H' % re.sub(r'\W', '_', name).upper())
    lines.append('#include "../include/gt_types.h"')
    lines.append('')
    needed = set(s for s in types.keys() if db.get(s))
    changed = True
    while changed:
        changed = False
        for sname in list(needed):
            st = db.get(sname)
            if not st:
                continue
            for f in st.fields:
                if f.kind == 'ptr':
                    continue
                dep = f.ptr_target if f.kind in ('struct', 'array') else None
                dep = dep or f.base_ctype
                dep = db.canonical_name(dep) if dep else dep
                if dep and db.get(dep) and dep not in needed:
                    needed.add(dep)
                    changed = True
    ordered = []
    visited = set()
    temp = set()
    def visit(sname):
        if sname in visited or sname in temp:
            return
        temp.add(sname)
        st = db.get(sname)
        if st:
            for f in st.fields:
                if f.kind == 'ptr':
                    continue
                dep = f.ptr_target if f.kind in ('struct', 'array') else None
                dep = dep or f.base_ctype
                dep = db.canonical_name(dep) if dep else dep
                if dep and dep != sname and dep in needed:
                    visit(dep)
        temp.discard(sname)
        visited.add(sname)
        ordered.append(sname)
    for sname in sorted(needed):
        visit(sname)
    forward = set(ordered)
    prim = {'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'float', 'double', 'char', 'short', 'int', 'long', 'void', 'bool', 'const'}
    for sname in needed:
        st = db.get(sname)
        if not st:
            continue
        for f in st.fields:
            for t in (f.base_ctype, f.ptr_target):
                if not t:
                    continue
                t = db.canonical_name(t)
                t = t.replace('*', '').strip()
                t = re.sub(r'^const\s+', '', t)
                if t and t not in prim and re.match(r'^[A-Za-z_]\w*$', t):
                    forward.add(t)
    for sname in sorted(forward):
        lines.append('typedef struct %s %s;' % (sname, sname))
    lines.append('')
    for sname in ordered:
        st = db.get(sname)
        if not st:
            continue
        b = types.get(sname, {'placeholders': [], 'conflicts': [], 'fields': {}})
        phs = {int(p['offset'], 16): p for p in b.get('placeholders', [])}
        entries = []  # (off, size, decl, name, is_pad)
        used_ph = set()
        for f in st.fields:
            if f.is_padding:
                inside = [p for o, p in sorted(phs.items()) if f.off <= o < f.end]
                if inside:
                    cur = f.off
                    for p in inside:
                        po = int(p['offset'], 16)
                        w = p['width']
                        if po > cur:
                            entries.append((cur, po - cur, 'u8 pad_%x[%d];' % (cur, po - cur), 'pad_%x' % cur, True))
                        entries.append((po, w, '%s %s;' % (p['type'], p['name']), p['name'], False))
                        used_ph.add(po)
                        cur = po + w
                    if cur < f.end:
                        entries.append((cur, f.end - cur, 'u8 pad_%x[%d];' % (cur, f.end - cur), 'pad_%x' % cur, True))
                    continue
            entries.append((f.off, f.size, _field_decl(f), f.name, f.is_padding))
        for po, p in sorted(phs.items()):
            if po in used_ph:
                continue
            if any(o <= po < o + sz for (o, sz, _d, _n, _pad) in entries):
                continue
            entries.append((po, p['width'], '%s %s;' % (p['type'], p['name']), p['name'], False))
        entries.sort(key=lambda x: (x[0], x[3]))
        accesses = sum(len(v.get('accesses', [])) for v in b.get('fields', {}).values()) + sum(len(p['accesses']) for p in b.get('placeholders', []))
        lines.append('/* %s: %s; %d access site(s) */' % (
            sname, db.field_owner.get(sname, 'inferred'), accesses))
        is_union = bool(getattr(st, 'is_union', False))
        lines.append('typedef %s __attribute__((packed)) %s {' % ('union' if is_union else 'struct', sname))
        used_names = set()
        asserts = []
        cursor = 0
        if is_union:
            for off, sz, decl, nm, is_pad in entries:
                if nm in used_names or is_pad:
                    continue
                used_names.add(nm)
                lines.append('    %-34s /* +0x%x */' % (decl, off))
                asserts.append((off, nm))
                cursor = max(cursor, off + sz)
        else:
            i = 0
            while i < len(entries):
                off, sz, decl, nm, is_pad = entries[i]
                group = [entries[i]]
                j = i + 1
                while j < len(entries) and entries[j][0] == off:
                    group.append(entries[j])
                    j += 1
                i = j
                if off > cursor:
                    padnm = 'pad_gap_%x' % cursor
                    while padnm in used_names:
                        padnm += '_'
                    used_names.add(padnm)
                    lines.append('    %-34s /* +0x%x */' % ('u8 %s[0x%x];' % (padnm, off - cursor), cursor))
                    cursor = off
                if off < cursor:
                    continue
                good = []
                for g in group:
                    goff, gsz, gdecl, gnm, gpad = g
                    if gnm in used_names:
                        continue
                    if gpad and len(group) > 1:
                        continue
                    used_names.add(gnm)
                    good.append(g)
                if not good:
                    continue
                if len(good) > 1:
                    lines.append('    union __attribute__((packed)) {')
                    for goff, gsz, gdecl, gnm, gpad in good:
                        lines.append('        %-30s /* +0x%x */' % (gdecl, goff))
                        asserts.append((goff, gnm))
                    lines.append('    };')
                else:
                    goff, gsz, gdecl, gnm, gpad = good[0]
                    lines.append('    %-34s /* +0x%x */' % (gdecl, goff))
                    if not gpad:
                        asserts.append((goff, gnm))
                cursor = max(cursor, max(g[0] + g[1] for g in good))
        target_size = st.size
        if target_size < cursor:
            target_size = cursor
        if not is_union and target_size > cursor:
            tailnm = 'tail_pad'
            while tailnm in used_names:
                tailnm += '_'
            lines.append('    %-34s /* +0x%x */' % ('u8 %s[0x%x];' % (tailnm, target_size - cursor), cursor))
            cursor = target_size
        lines.append('} %s;' % sname)
        lines.append('#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4')
        for off, nm in asserts:
            lines.append('_Static_assert(offsetof(%s, %s) == 0x%x, "%s.%s offset");' % (sname, nm, off, sname, nm))
        lines.append('_Static_assert(sizeof(%s) == 0x%x, "%s size");' % (sname, target_size, sname))
        lines.append('#endif')
        for c in b.get('conflicts', []):
            lines.append('/* CONFLICT: %s */' % json.dumps(c, sort_keys=True))
        lines.append('')
    lines.append('#endif')
    return '\n'.join(lines) + '\n'


if __name__ == '__main__':
    import sys
    folder = sys.argv[1] if len(sys.argv) > 1 else None
    fmap = collect(folder)
    print(json.dumps({'folder': folder, 'functions': fmap['functions'], 'records': fmap['records'],
                      'types': len(fmap['types']),
                      'placeholders': sum(len(v['placeholders']) for v in fmap['types'].values()),
                      'conflicts': sum(len(v['conflicts']) for v in fmap['types'].values())}))
