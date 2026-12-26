"""Inputs for the shared generator: Ghidra decomp, names, EBOOT metadata, field maps."""
import glob
import json
import os
import re
import struct

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
# Same override as tools/ghidra/import_export.py: generate from an alternate export.
DECOMP = os.environ.get('GT_DECOMP_DIR') or os.path.join(ROOT, 'decomp')
DECOMP_C = os.path.join(DECOMP, 'c')
EBOOT = os.path.join(ROOT, 'build', 'EBOOT.dec.BIN')
LOAD = 0x08804000
TEXT_OFF = 0xc0


def _addr(v):
    if isinstance(v, int):
        return v
    return int(str(v), 16)


class Inputs:
    def __init__(self):
        self.funcs = {}
        self.decomp_file = {}
        for line in open(os.path.join(DECOMP, 'functions.jsonl'), errors='ignore'):
            if not line.strip():
                continue
            r = json.loads(line)
            a = _addr(r['addr'])
            self.funcs[a] = r
            cf = r.get('c_file')
            if cf:
                p = os.path.join(ROOT, cf)
                if os.path.exists(p):
                    self.decomp_file[a] = p
        for p in glob.glob(os.path.join(DECOMP_C, '*.c')):
            m = re.match(r'([0-9a-fA-F]{8})_', os.path.basename(p))
            if m:
                a = int(m.group(1), 16)
                self.decomp_file.setdefault(a, p)
        self.names = {}
        np = os.path.join(DECOMP, 'names.json')
        if os.path.exists(np):
            for k, v in json.load(open(np)).items():
                self.names[_addr(k)] = v.get('name')
        self.amt_map = {}
        AP = os.path.join(ROOT, 'config', 'amt911_map.jsonl')
        if os.path.exists(AP):
            for line in open(AP, errors='ignore'):
                if not line.strip():
                    continue
                r = json.loads(line)
                self.amt_map[_addr(r['addr'])] = r
        self.imports = []
        ip = os.path.join(ROOT, 'tools', 'trace', 'imports.json')
        if os.path.exists(ip):
            self.imports = json.load(open(ip))
        self.argmask = {}
        p = os.path.join(ROOT, 'work', 'diff', 'argmask.txt')
        if os.path.exists(p):
            for line in open(p):
                q = line.split()
                if len(q) >= 2:
                    a = _addr(q[0])
                    if a >= LOAD:
                        a -= LOAD
                    self.argmask[a] = int(q[1], 16)
        self.retmask = {}
        p = os.path.join(ROOT, 'work', 'diff', 'retmask.txt')
        if os.path.exists(p):
            for line in open(p):
                q = line.split()
                if len(q) >= 2:
                    a = _addr(q[0])
                    if a >= LOAD:
                        a -= LOAD
                    try:
                        self.retmask[a] = int(q[1])
                    except ValueError:
                        pass
        self.thunks = {}
        p = os.path.join(ROOT, 'work', 'diff', 'thunks.txt')
        if os.path.exists(p):
            for line in open(p):
                q = line.split()
                if len(q) >= 2:
                    self.thunks[_addr(q[0])] = _addr(q[1])
        self.argc = {}
        p = os.path.join(ROOT, 'work', 'diff', 'argc.txt')
        if os.path.exists(p):
            for line in open(p):
                q = line.split()
                if len(q) >= 2:
                    self.argc[_addr(q[0])] = int(q[1])
        self._eboot = None
        self._addr_relocs = None
        self._relocs = None
        self.field_records = self._load_field_records()

    @property
    def eboot(self):
        if self._eboot is None:
            self._eboot = open(EBOOT, 'rb').read()
        return self._eboot

    def _load_addr_relocs(self):
        """Sorted [(lo16 site, target)] of every relocated HI16/LO16 address computation (addiu/ori)."""
        d = self.eboot
        phoff, phnum = struct.unpack_from('<I', d, 0x1C)[0], struct.unpack_from('<H', d, 0x2C)[0]
        segs = [struct.unpack_from('<IIIIIIII', d, phoff + i * 32) for i in range(phnum)]
        shoff, shnum = struct.unpack_from('<I', d, 0x20)[0], struct.unpack_from('<H', d, 0x30)[0]
        his, los = [], []
        for i in range(shnum):
            sh = struct.unpack_from('<IIIIII', d, shoff + i * 40)
            if sh[1] != 0x700000A0:
                continue
            for off, info in struct.iter_unpack('<II', d[sh[4]:sh[4] + sh[5]]):
                rtype, pseg = info & 0xFF, (info >> 8) & 0xFF
                if rtype not in (5, 6) or pseg >= len(segs) or segs[pseg][0] != 1:
                    continue
                loc = segs[pseg][2] + off
                w = struct.unpack_from('<I', d, segs[pseg][1] + off)[0]
                if rtype == 5:
                    his.append((loc, (w >> 16) & 31, w & 0xFFFF))
                elif (w >> 26) in (0x09, 0x0D):   # addiu/ori: the address itself, not a load
                    los.append((loc, (w >> 21) & 31, w & 0xFFFF))
        his.sort()
        out = []
        j = 0
        last = {}
        for loc, rs, imm in sorted(los):
            while j < len(his) and his[j][0] < loc:
                last[his[j][1]] = his[j][2]
                j += 1
            if rs in last:
                out.append((loc, ((last[rs] << 16) + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF))
        return out

    def reloc_at(self, loc):
        """(type, address-base vaddr) of the PSP relocation on the code word at ELF VA `loc`, or None.

        The loader adds the base segment's address to the word's immediate: data addresses
        (segment 1 at 0x4d8500) are segment-relative in the file."""
        if self._relocs is None:
            d = self.eboot
            phoff, phnum = struct.unpack_from('<I', d, 0x1C)[0], struct.unpack_from('<H', d, 0x2C)[0]
            segs = [struct.unpack_from('<IIIIIIII', d, phoff + i * 32) for i in range(phnum)]
            shoff, shnum = struct.unpack_from('<I', d, 0x20)[0], struct.unpack_from('<H', d, 0x30)[0]
            self._relocs = {}
            for i in range(shnum):
                sh = struct.unpack_from('<IIIIII', d, shoff + i * 40)
                if sh[1] != 0x700000A0:
                    continue
                for off, info in struct.iter_unpack('<II', d[sh[4]:sh[4] + sh[5]]):
                    oseg, aseg = (info >> 8) & 0xFF, (info >> 16) & 0xFF
                    if oseg < len(segs) and aseg < len(segs) and segs[oseg][0] == 1:
                        self._relocs[segs[oseg][2] + off] = (info & 0xFF, segs[aseg][2])
        return self._relocs.get(loc)

    def code_addr_refs(self, addr, size):
        """Addresses the original function at `addr` computes as relocated values (`lui`+`addiu`).

        Ghidra prints a small constant and a real EBOOT address the same way (`FUN_x`, `&DAT_x`);
        only the relocation tells an address the loader moves from a number that stays put."""
        if self._addr_relocs is None:
            self._addr_relocs = self._load_addr_relocs()
        import bisect
        rel = self._addr_relocs
        i = bisect.bisect_left(rel, (addr, -1))
        out = set()
        while i < len(rel) and rel[i][0] < addr + size:
            out.add(rel[i][1])
            i += 1
        return out

    def _load_field_records(self):
        recs = []
        for p in sorted(glob.glob(os.path.join(ROOT, 'work', 'fieldmap', '*.records.jsonl'))):
            try:
                for line in open(p, errors='ignore'):
                    if line.strip():
                        recs.append(json.loads(line))
            except Exception:
                pass
        return recs

    def argmask_for(self, addr):
        return self.argmask.get(addr)

    def retmask_for(self, addr):
        return self.retmask.get(addr)

    def row(self, addr):
        amt = self.amt_map.get(addr, {})
        name = amt.get('name') or self.names.get(addr) or 'FUN_%08x' % addr
        return {
            'addr': '0x%08x' % addr,
            'name': name,
            'their_file': amt.get('their_file'),
            'their_status': amt.get('their_status'),
            'their_name': amt.get('their_name'),
            'callees': list((self.funcs.get(addr) or {}).get('callees') or []),
        }

    def fmeta(self, addr):
        r = dict(self.funcs.get(addr, {}))
        cf = r.get('c_file')
        if cf and not os.path.exists(os.path.join(ROOT, cf)):
            if addr in self.decomp_file:
                r['c_file'] = os.path.relpath(self.decomp_file[addr], ROOT)
            else:
                r['c_file'] = None
        elif not cf and addr in self.decomp_file:
            r['c_file'] = os.path.relpath(self.decomp_file[addr], ROOT)
        r.setdefault('data_refs', {})
        r.setdefault('size', self.func_size_from_elf(addr))
        refs = self.code_addr_refs(addr, int(r['size']))
        r['code_addr_refs'] = sorted(refs)
        # Ghidra prints a duplicate-named entry by the name, whose suffix is another entry's address
        # (0x227d50 is `fn_str_groupname_00227a74`): map such names to the address really computed.
        alias = {}
        for a in refs:
            nm = (self.funcs.get(a) or {}).get('name') or ''
            m = re.search(r'_([0-9a-fA-F]{8})$', nm)
            if m and int(m.group(1), 16) != a:
                alias[nm] = a
        r['code_addr_alias'] = alias
        return r

    def func_size_from_elf(self, addr):
        # Fall back to the next known function start when metadata lacks size.
        if addr not in self.decomp_file:
            return 8
        starts = sorted(a for a in self.decomp_file if a >= addr)
        idx = starts.index(addr)
        if idx + 1 < len(starts):
            return starts[idx + 1] - addr
        return 8

    def decomp_text(self, addr):
        p = self.decomp_file.get(addr)
        if not p:
            return None
        return open(p, errors='ignore').read()

    def code_bytes(self, addr, n):
        off = TEXT_OFF + addr
        if off + n > len(self.eboot):
            return None
        return self.eboot[off:off + n]

    def word(self, addr):
        b = self.code_bytes(addr, 4)
        return struct.unpack('<I', b)[0] if b else None

    def amt911_body(self, addr):
        """Return (source_path, line_text) for the amt911 adaptation when present."""
        row = self.amt_map.get(addr, {})
        tf = row.get('their_file')
        if not tf or not row.get('their_addr'):
            return None
        base = os.path.join(ROOT, 'work', 'amt911', 'gran-turismo-decomp')
        p = os.path.join(base, tf)
        if not os.path.exists(p):
            return None
        lines = open(p, errors='ignore').read().splitlines()
        a, b = row.get('their_line_start'), row.get('their_line_end')
        if a and b:
            return ('\n'.join(lines[max(0, a - 1):b]), p)
        return ('\n'.join(lines), p)
