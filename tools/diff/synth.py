#!/usr/bin/env python3
"""Synthetic context seeds typed from rewrite headers.

For a function without captured contexts, build guest memory objects from the
subsystem header's struct declarations (field layout checked with psp-gcc's
sizeof/offsetof) and wire pointer arguments into a small pointer graph in the
synthetic arena.  Context files use the same GTDCTX01 page-diff format as
captured contexts, relative to work/diff/ctx/_base.z.
"""
import hashlib
import multiprocessing
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PSP = Path(os.path.expanduser("~/pspdev/bin"))
RAM_BASE = 0x08000000
RAM_SIZE = 32 * 1024 * 1024
VRAM_BASE = 0x04000000
VRAM_SIZE = 2 * 1024 * 1024
ARENA_START = 0x09C00000
ARENA_LIMIT = 0x09EC0000
SP = 0x09F80000
GP = 0x08CE9390
# Outside EBOOT code: 0x08B04000 collides with function entry 0x00300000.
RET_ADDR = 0x08F00000
IMPORT_STUB = 0x08C7B200

PRIM_SIZE = {
    "u8": 1, "s8": 1, "char": 1, "int8_t": 1, "uint8_t": 1, "bool": 1, "_Bool": 1,
    "u16": 2, "s16": 2, "short": 2, "int16_t": 2, "uint16_t": 2,
    "u32": 4, "s32": 4, "int": 4, "unsigned": 4, "float": 4, "int32_t": 4, "uint32_t": 4,
    "u64": 8, "s64": 8, "double": 8, "int64_t": 8, "uint64_t": 8, "long long": 8,
    "void": 0, "size_t": 4, "uintptr_t": 4, "intptr_t": 4,
}

def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    s = re.sub(r"//[^\n]*", " ", s)
    return s
def read_with_includes(path, visited=None):
    path = Path(path)
    key = str(path.resolve()) if path.exists() else str(path)
    if visited is None:
        visited = set()
    if key in visited:
        return ""
    visited.add(key)
    text = strip_comments(path.read_text(errors="ignore"))
    # 32-bit pointer fields (gt_types.h) are plain pointers on the PSP.
    text = re.sub(r"\bGT_FNPTR32\(\s*\w+\s*\)\s*(\w+)", r"void (*\1)(void)", text)
    text = re.sub(r"\bGT_PTR32\(([^()]*)\)", r"\1 *", text)
    parts = []
    for m in re.finditer(r'^\s*#include\s+"([^"]+)"', text, re.M):
        inc = m.group(1)
        cand = path.parent / inc
        if not cand.is_file():
            cand = ROOT / "rewrite/include" / inc
        if cand.is_file():
            parts.append(read_with_includes(cand, visited))
    parts.append(text)
    return "\n".join(parts)


def split_top_level(s, sep=","):
    parts, depth, start = [], 0, 0
    for i, ch in enumerate(s):
        if ch in "([{<":
            depth += 1
        elif ch in ")]}>":
            depth -= 1
        elif ch == sep and depth == 0:
            parts.append(s[start:i])
            start = i + 1
    parts.append(s[start:])
    return parts

def parse_type_prefix(prefix, aliases):
    prefix = prefix.strip()
    stars = prefix.count("*")
    prefix = prefix.replace("*", " ").replace("const", " ").replace("volatile", " ").replace("static", " ").replace("register", " ")
    prefix = prefix.replace("struct", " ").replace("union", " ").replace("enum", " ")
    words = [w for w in prefix.split() if w]
    if not words:
        return "int", stars
    if words[0] in ("unsigned", "signed") and len(words) >= 2 and words[1] in ("int", "long"):
        if words[1] == "long":
            return "long long", stars
        words = words[:1]
    base = " ".join(words)
    if base in PRIM_SIZE:
        return base, stars
    if len(words) > 1 and words[0] in ("unsigned", "signed") and words[1] in ("char", "short", "int"):
        return {"char": "u8", "short": "u16", "int": "u32"}[words[1]], stars
    name = words[-1]
    resolved = aliases.get(name, name)
    if resolved.startswith("struct ") or resolved.startswith("union "):
        resolved = resolved.split(None, 1)[1]
    return resolved, stars

def parse_decl(part, base_override=None):
    """Parse one declarator; returns (name, base, ptr, array, bitfield, fnptr) or None."""
    part = part.strip()
    if not part:
        return None
    # function pointer: e.g. void (*slot)(void)
    fp = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", part)
    if fp:
        return (fp.group(1), "void", 1, False, False, True)
    # nested anonymous struct/union: skip
    if "{" in part:
        return None
    m = re.search(r"\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*(?::\s*\w+)?\s*$", part)
    if not m:
        return None
    name = m.group(1)
    arrays = m.group(2)
    bitfield = bool(re.search(r":\s*\w+\s*$", part))
    prefix = part[:m.start()]
    if base_override is not None:
        # subsequent comma declarator: prefix is only stars/qualifiers
        base, stars = base_override
        stars += prefix.count("*")
    else:
        if not prefix.strip() and part == name:
            return None
        base, stars = parse_type_prefix(prefix, {})
    return (name, base, stars, bool(arrays), bitfield, False)

def parse_header(header_path):
    text = read_with_includes(header_path)
    aliases = {}
    for m in re.finditer(r"typedef\s+([^;{}]+?)\s+([A-Za-z_]\w*)\s*;", text):
        t = " ".join(m.group(1).split())
        aliases[m.group(2)] = t
    structs = {}  # name -> list of field dicts
    pos = 0
    pat = re.compile(r"\b(?:typedef\s+)?(struct|union)\s*([A-Za-z_]\w*)?\s*\{")
    while True:
        m = pat.search(text, pos)
        if not m:
            break
        kind = m.group(1)
        tag = m.group(2)
        brace = text.find("{", m.start())
        depth, i = 0, brace
        while i < len(text):
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        body = text[brace + 1:i]
        tail_end = text.find(";", i + 1)
        tail = text[i + 1:tail_end]
        names = []
        if m.group(0).lstrip().startswith("typedef"):
            for n in tail.split(","):
                n = n.strip()
                nm = re.search(r"([A-Za-z_]\w*)\s*$", n)
                if nm:
                    names.append(nm.group(1))
        if tag:
            names.insert(0, tag)
        if names:
            fields = []
            for stmt in split_top_level(body, ";"):
                stmt = stmt.strip()
                if not stmt or stmt.startswith("#"):
                    continue
                stmt = " ".join(stmt.split())
                if "{" in stmt:
                    continue
                parts = split_top_level(stmt, ",")
                first = parse_decl(parts[0])
                if first is None:
                    continue
                base_override = (first[1], first[2])
                for pi, part in enumerate(parts):
                    d = first if pi == 0 else parse_decl(part, base_override)
                    if d is None:
                        continue
                    fname, base, ptr, array, bitfield, fnptr = d
                    if base.endswith("*"):
                        ptr += base.count("*")
                        base = base.replace("*", "").strip()
                    fields.append({"name": fname, "base": base, "ptr": ptr,
                                   "array": array, "bitfield": bitfield, "fnptr": fnptr})
            for nm in names:
                structs[nm] = fields
        pos = i + 1
    return structs, aliases

def probe_layout_records(header_path, structs):
    lines = [f'#include "{Path(header_path).name}"']
    meta = []
    idx = 0
    for sname, fields in structs.items():
        meta.append(("size", sname, None))
        lines.append(f"const unsigned gt_probe_{idx} = sizeof({sname});")
        idx += 1
        for f in fields:
            if f["bitfield"]:
                continue
            meta.append(("off", sname, f["name"]))
            lines.append(f"const unsigned gt_probe_{idx} = (unsigned)&((({sname} *)0)->{f['name']});")
            idx += 1
    inc = [f"-I{Path(header_path).parent}", f"-I{ROOT / 'rewrite/include'}"]
    with tempfile.TemporaryDirectory() as td:
        c = Path(td) / "probe.c"
        s = Path(td) / "probe.s"
        for attempt in range(12):
            c.write_text("\n".join(lines) + "\n")
            r = subprocess.run([str(PSP / "psp-gcc"), "-std=gnu89", "-G0", "-mno-abicalls",
                                "-fno-pic", "-S", str(c), "-o", str(s)] + inc,
                               capture_output=True, text=True)
            if r.returncode == 0:
                break
            bad = set()
            for em in re.finditer(r"probe\.c:(\d+):", r.stderr):
                ln = int(em.group(1))
                if 2 <= ln <= len(lines):
                    bad.add(ln - 2)
            if not bad:
                bad = {i for i, (k, _, _) in enumerate(meta) if k == "off"}
            keep = [i for i in range(len(meta)) if i not in bad]
            lines = [lines[0]] + [lines[1 + i] for i in keep]
            meta = [meta[i] for i in keep]
            idx = len(meta)
            if not lines[1:]:
                return {}
        if r.returncode != 0:
            return {}
        asm = s.read_text()
    vals = {}
    cur = None
    for line in asm.splitlines():
        lm = re.match(r"^(gt_probe_\d+):", line)
        if lm:
            cur = lm.group(1)
            continue
        if cur is not None:
            wm = re.match(r"\s*\.word\s+(-?\d+)", line)
            if wm:
                vals[cur] = int(wm.group(1))
                cur = None
            elif re.match(r"\s*\.(space|zero)\s+4\b", line):
                vals[cur] = 0
                cur = None
    out = {}
    for i, (kind, sname, field) in enumerate(meta):
        v = vals.get(f"gt_probe_{i}")
        if v is None:
            continue
        rec = out.setdefault(sname, {"size": 0, "offsets": {}})
        if kind == "size":
            rec["size"] = v
        else:
            rec["offsets"][field] = v
    return out

def parse_prototype(header_path, src_path, func_name, aliases):
    for p in [Path(header_path), Path(src_path)]:
        text = strip_comments(p.read_text(errors="ignore"))
        # find declaration/definition of func_name
        for m in re.finditer(rf"\b{re.escape(func_name)}\s*\(([^;{{}}]*)\)\s*(?:;|\{{)", text):
            params = m.group(1).strip()
            if params in ("void", ""):
                return []
            out = []
            for part in split_top_level(params, ","):
                part = part.strip()
                if not part or part == "...":
                    continue
                # strip trailing parameter name when present
                name = None
                pm = re.search(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*$", part)
                if pm:
                    cand = pm.group(1)
                    # if the whole part is just a type, don't treat as name
                    pret = part[:pm.start()]
                    if pret.strip() not in ("", "*", "const", "struct", "union", "unsigned", "signed") and not pret.rstrip().endswith("."):
                        if cand not in PRIM_SIZE and not cand in aliases and " " in part.strip() or "*" in pret:
                            name = cand
                if name is not None:
                    base_part = part[:part.rfind(name)]
                else:
                    base_part = part
                base_part = base_part.strip()
                array = bool(re.search(r"\[[^\]]*\]", base_part))
                base, stars = parse_type_prefix(base_part, aliases)
                if array:
                    stars = max(stars, 1)
                    base_part = re.sub(r"\[[^\]]*\]", " ", base_part)
                    base, stars = parse_type_prefix(base_part, aliases)
                    stars = max(stars, 1)
                out.append({"name": name or f"arg{len(out)}", "base": base,
                            "ptr": stars, "array": array})
            return out
        # fallback: any prototype (for functions declared via macro alias in header, name may differ)
    return None

class SynthBuilder:
    def __init__(self, header_path, structs, layout, baseline_ram, seed, vtables=None):
        self.structs = structs
        self.layout = layout
        self.vtables = vtables or {}
        self.baseline = baseline_ram
        self.seed = seed
        self.arena = ARENA_START
        self.pages = {}  # ram page index -> bytearray(4096)
        self.strings = ["dir/sub/name", "/", "/file.bin", "", "GT.VOL", "disc0:/PSP_GAME/USRDIR/GT.VOL"]
        self.rng = int.from_bytes(hashlib.sha256(str(seed).encode()).digest()[:8], "little")

    def next_rand(self):
        self.rng = (self.rng * 6364136223846793005 + 1442695040888963407) & ((1 << 64) - 1)
        return (self.rng >> 33) & 0x7FFFFFFF

    def page(self, idx):
        p = self.pages.get(idx)
        if p is None:
            off = idx * 4096
            p = bytearray(self.baseline[off:off + 4096])
            self.pages[idx] = p
        return p

    def write(self, addr, data):
        addr &= 0x1FFFFFFF
        off = 0
        while off < len(data):
            a = addr + off
            idx = (a - RAM_BASE) // 4096
            poff = (a - RAM_BASE) % 4096
            n = min(len(data) - off, 4096 - poff)
            p = self.page(idx)
            p[poff:poff + n] = data[off:off + n]
            off += n

    def alloc(self, size):
        size = max(size, 1)
        self.arena = (self.arena + 15) & ~15
        if self.arena + size > ARENA_LIMIT:
            return None
        a = self.arena
        self.arena += size
        self.write(a, b"\x00" * size)
        return a

    def scalar_bytes(self, base, field_name, seedmix):
        size = PRIM_SIZE.get(base, 4)
        picks = [0, 1, 2, 3, 4, 7, 8, 16, 32, 64, 0x40, 0x80, 0x100, 0x200, 0x800,
                 0x1000, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF]
        low = field_name.lower()
        if "magic" in low:
            picks = [0x71D319F3, 0x515111D3, 0]
        elif "kind" in low:
            picks = [0, 0, 2, 9, 1, 3]
        elif "type" in low:
            picks = [1, 2, 3, 0]
        elif any(w in low for w in ("flag", "state", "status", "mode", "depth")):
            picks = [0, 1, 2, 3, 4, 5, 7, 8, 9, 0x10, 0x800]
        elif any(w in low for w in ("size", "len", "count", "index", "block", "offset", "page")):
            picks = [0, 1, 2, 3, 4, 8, 16, 31, 32, 64, 128, 512, 0x800, 0x1000]
        v = picks[seedmix % len(picks)]
        if size == 1:
            return bytes([v & 0xFF])
        if size == 2:
            return struct.pack("<H", v & 0xFFFF)
        if size == 4:
            return struct.pack("<I", v & 0xFFFFFFFF)
        if size == 8:
            hi = picks[(seedmix + 1) % len(picks)]
            return struct.pack("<II", v & 0xFFFFFFFF, hi & 0xFFFFFFFF)
        return struct.pack("<I", v & 0xFFFFFFFF)

    def is_struct(self, base):
        return base in self.structs

    def fill_struct(self, sname, depth, seedmix):
        addr = self.alloc(self.layout[sname]["size"]) if sname in self.layout else None
        if addr is None:
            addr = self.alloc(0x100)
            return addr
        self.fill_into(addr, sname, depth, seedmix, limit=0x10000)
        return addr

    def fill_into(self, addr, sname, depth, seedmix, limit):
        fields = self.structs.get(sname, [])
        layout = self.layout.get(sname)
        if not layout:
            return
        offsets = layout["offsets"]
        size = layout["size"]
        for fi, f in enumerate(fields):
            off = offsets.get(f["name"])
            if off is None:
                continue
            mix = seedmix * 131 + fi * 17 + len(f["name"])
            nxt = size
            for of in sorted(offsets.values()):
                if of > off:
                    nxt = min(nxt, of)
            span = max(1, nxt - off)
            if f["fnptr"]:
                n = max(1, span // 4)
                self.write(addr + off, b"".join(struct.pack("<I", IMPORT_STUB) for _ in range(min(n, 64))))
                continue
            if f["array"]:
                if f["base"] in ("char", "u8", "s8"):
                    s = self.strings[mix % len(self.strings)].encode()
                    self.write(addr + off, (s[:max(0, span - 1)] + b"\x00" * max(0, span - len(s)))[:span])
                continue
            if f["ptr"]:
                target = None
                ptr_depth = depth + 1
                low = f["name"].lower()
                if low in ("vtbl", "vtable") and f["base"] in self.vtables:
                    target = self.vtables[f["base"]]
                elif f["ptr"] >= 1 and f["base"] in ("char", "u8", "s8") and "path" not in low:
                    target = self.alloc_string("text", mix)
                elif f["ptr"] >= 1 and self.is_struct(f["base"]):
                    if depth < 2:
                        target = self.fill_struct(f["base"], depth + 1, mix)
                    else:
                        target = 0
                elif f["base"] in ("u8", "s8", "char"):
                    tlen = 0x40
                    low = f["name"].lower()
                    if any(w in low for w in ("block", "buffer", "hash")):
                        tlen = 0x400
                    elif "page" in low or "bound" in low:
                        tlen = 0x100
                    if any(w in low for w in ("key", "text", "chars", "name", "str")):
                        target = self.alloc_string("text", mix)
                    else:
                        target = self.alloc(tlen)
                        if target:
                            self.write(target, bytes((mix + i * 7) & 0xFF for i in range(min(tlen, 0x80))))
                else:
                    target = self.alloc(0x100)
                if target is None:
                    target = 0
                self.write(addr + off, struct.pack("<I", target))
                continue
            if self.is_struct(f["base"]):
                if depth < 3 and off + self.layout[f["base"]]["size"] <= size:
                    self.fill_into(addr + off, f["base"], depth + 1, mix, limit)
                continue
            sz = PRIM_SIZE.get(f["base"], 4)
            if off + sz <= size:
                self.write(addr + off, self.scalar_bytes(f["base"], f["name"], mix))

    def alloc_string(self, kind, mix):
        if kind == "path":
            s = ["dir/sub/name", "/", "file.bin", "", "/prx", "/ms0"][mix % 6].encode()
        else:
            s = ["abc", "0", "test", ""][mix % 4].encode()
        a = self.alloc(len(s) + 17)
        if a:
            # PSP shared strings store their length at text - 12.
            self.write(a + 4, struct.pack("<I", len(s)))
            self.write(a + 16, s + b"\x00")
            return a + 16
        return 0

    def setup_args(self, proto, stack_words):
        # PSP EABI: float/double args go to the independent FPR sequence
        # f12..f19; integer/pointer args go to a0..a3, t0..t3, then stack.
        gpr_slots = []
        fpr = {}
        f_index = 0
        mix = self.seed * 977
        range_pairs = {}
        for pi, p in enumerate(proto or []):
            if not (p["ptr"] or p["array"]) or not p["name"]:
                continue
            low = p["name"].lower()
            if low in ("first", "begin", "start"):
                for pj in range(pi + 1, len(proto or [])):
                    q = proto[pj]
                    if (q["ptr"] or q["array"]) and q["base"] == p["base"] and (q["name"] or "").lower() in ("last", "end", "finish"):
                        range_pairs[pi] = pj
                        range_pairs[pj] = pi
                        break
        range_addrs = {}
        def next_fpr():
            nonlocal f_index
            idx = f_index
            f_index += 1
            return 12 + idx
        for pi, p in enumerate(proto or []):
            mix += pi * 41 + len(p["name"])
            base = p["base"]
            is_fp = (not p["ptr"] and not p["array"] and base in ("float", "double"))
            if is_fp:
                sz = PRIM_SIZE.get(base, 4)
                b = self.scalar_bytes(base, p["name"], mix)
                if sz == 8:
                    if f_index % 2 == 1:
                        next_fpr()
                    lo, hi = struct.unpack("<II", b[:8].ljust(8, b"\0"))
                    fpr[next_fpr()] = lo
                    fpr[next_fpr()] = hi
                else:
                    val = int.from_bytes(b[:4].ljust(4, b"\0"), "little")
                    if f_index < 8:
                        fpr[next_fpr()] = val
                    else:
                        # Spill surplus FPR args to the stack in word order.
                        stack_words.append((SP + 16 + 4 * len(stack_words), struct.pack("<I", val)))
                continue
            if p["ptr"] or p["array"]:
                low = (p["name"] or "").lower()
                target = None
                if pi in range_pairs:
                    other = range_pairs[pi]
                    if pi < other:
                        esize = self.layout.get(base, {}).get("size", PRIM_SIZE.get(base, 4))
                        count = 3
                        first = self.alloc(esize * count)
                        for k in range(count):
                            if first is None:
                                break
                            ea = first + k * esize
                            if self.is_struct(base):
                                self.fill_into(ea, base, 1, mix + k * 37, 0x10000)
                            else:
                                self.write(ea, bytes((mix + k * 13 + j * 7) & 0xFF for j in range(esize)))
                        range_addrs[pi] = first or 0
                        range_addrs[other] = (first or 0) + (esize * count if first else 0)
                    target = range_addrs.get(pi, 0)
                elif base in ("char", "s8", "u8") and ("path" in low or "str" in low or "name" in low or (proto and len(proto) >= 3 and pi == 2)):
                    target = self.alloc_string("path", mix)
                elif self.is_struct(base):
                    target = self.fill_struct(base, 0, mix)
                elif base in ("char", "s8", "u8"):
                    if mix % 2 == 0:
                        target = self.alloc_string("path", mix)
                    else:
                        target = self.alloc(0x100)
                        if target:
                            self.write(target, bytes((mix + i) & 0xFF for i in range(0x100)))
                else:
                    target = self.alloc(0x100)
                    if target:
                        self.write(target, bytes((mix + i * 3) & 0xFF for i in range(0x100)))
                gpr_slots.append((target or 0) & 0xFFFFFFFF)
            else:
                sz = PRIM_SIZE.get(base, 4)
                if sz == 8:
                    if len(gpr_slots) % 2 == 1:
                        gpr_slots.append(0)  # 64-bit pair alignment padding
                    b = self.scalar_bytes("u64", p["name"], mix)
                    lo, hi = struct.unpack("<II", b[:8].ljust(8, b"\0"))
                    gpr_slots.extend([lo, hi])
                else:
                    b = self.scalar_bytes(base, p["name"], mix)
                    gpr_slots.append(int.from_bytes(b[:4].ljust(4, b"\0"), "little"))
        gpr = {}
        for i, v in enumerate(gpr_slots[:8]):
            gpr[4 + i] = v
        for j, v in enumerate(gpr_slots[8:]):
            stack_words.append((SP + 16 + 4 * j, struct.pack("<I", v & 0xFFFFFFFF)))
        return gpr, fpr

    def build(self, addr, proto, out_path):
        # clear a synthetic stack window (frames differ across compilers)
        stack_words = []
        self.write(SP - 0x8000, b"\x00" * 0x8400)
        gpr, fpr = self.setup_args(proto, stack_words)
        self.write(SP + 16, b"\x00" * 0x200)
        for a, data in stack_words:
            self.write(a, data)
        header = bytearray(932)
        header[0:8] = b"GTDCTX01"
        struct.pack_into("<II", header, 8, addr, 1)
        regs = [0] * 32
        regs[28] = GP
        regs[29] = SP
        regs[31] = RET_ADDR
        for r, v in gpr.items():
            regs[r] = v
        struct.pack_into("<32I", header, 16, *regs)
        struct.pack_into("<4I", header, 144, 0, 0, addr, 0)  # hi, lo, pc, fcr31
        fpr_regs = [0] * 32
        for idx, val in fpr.items():
            if 0 <= idx < 32:
                fpr_regs[idx] = val & 0xFFFFFFFF
        struct.pack_into("<32I", header, 160, *fpr_regs)
        header[868:932] = b"synth".ljust(64, b"\x00")
        payload = bytearray(header)
        payload += struct.pack("<I", len(self.pages))
        for idx in sorted(self.pages):
            payload += struct.pack("<II", 0, idx)
            payload += bytes(self.pages[idx])
        out_path = Path(out_path)
        out_path.parent.mkdir(parents=True, exist_ok=True)
        # Atomic replace: another batch's runner may be reading this shared context.
        fd, tmp = tempfile.mkstemp(dir=out_path.parent, prefix=f".{out_path.name}.", suffix=".tmp")
        with os.fdopen(fd, "wb") as f:
            f.write(b"GTDCTX01" + zlib.compress(bytes(payload), 6))
        os.replace(tmp, out_path)

def load_baseline_ram(base_z):
    data = Path(base_z).read_bytes()
    if data[:8] != b"GTDBASE1":
        raise SystemExit("bad baseline magic")
    raw = zlib.decompress(data[8:])
    return raw[:RAM_SIZE]

def parse_vtable_symbols(header_path):
    text = read_with_includes(header_path)
    out = {}
    for m in re.finditer(r"extern\s+(?:const\s+)?([A-Za-z_]\w*)\s+(?:const\s+)?\*?\s*[A-Za-z_]\w*_([0-9a-fA-F]{8})\s*\[\s*\]", text):
        typ, hexaddr = m.group(1), m.group(2)
        if typ == "void":
            continue
        out[typ] = 0x08804000 + int(hexaddr, 16)
    return out

def prepare_header(header_path):
    structs, aliases = parse_header(header_path)
    layout = probe_layout_records(header_path, structs)
    vtables = parse_vtable_symbols(header_path)
    return structs, layout, aliases, vtables

def generate_for_function(header_path, src_path, addr, out_dir, base_ram, seeds=2, prepared=None):
    func_name = Path(src_path).stem
    text = strip_comments(Path(src_path).read_text(errors="ignore"))
    if not re.search(rf"\b{re.escape(func_name)}\s*\(", text):  # file not named after its function
        defined = re.findall(r"^[A-Za-z_][^;{}()#]*?\b(\w+)\s*\([^;{}]*\)\s*\{", text, re.M)
        func_name = defined[-1] if defined else func_name
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    if prepared is None:
        prepared = prepare_header(header_path)
    structs, layout, aliases, vtables = prepared
    proto = parse_prototype(header_path, src_path, func_name, aliases)
    for i in range(seeds):
        b = SynthBuilder(header_path, structs, layout, base_ram, seed=i + 1, vtables=vtables)
        b.build(addr, proto, out_dir / f"{i}.bin")
    return len(structs), len(layout), proto

def find_header(src, name):
    """The folder header that declares a function, else the first one."""
    hdrs = sorted(src.parent.glob("*.h"))
    for h in hdrs:
        t = h.read_text(errors="ignore")
        if re.search(rf"\b{re.escape(name)}\s*\(", t) or f"define {name} " in t or f"define {name}\t" in t:
            return h
    if hdrs:
        return hdrs[0]
    # a source outside rewrite/ (a mutant) names its folder's header by path
    named = re.search(r'^\s*#include\s+"([^"]+)"', src.read_text(errors="ignore"), re.M)
    header = src.parent / named.group(1) if named else None
    return header if header and header.is_file() else None

_prepared = {}  # header -> prepare_header(), per process
_base_ram = None

def generate_missing(job):
    """(job, folder with seeds, error). The folder is named after everything the seeds come
    from and appears complete, so worktrees with different sources share work/diff/synth."""
    global _base_ram
    addr = job[0]
    src = ROOT / job[1]
    try:
        header = find_header(src, src.stem)
        if header is None:
            raise ValueError("no folder header to type the arguments from")
        text = Path(__file__).read_text() + read_with_includes(header) + src.read_text(errors="ignore")
        out = ROOT / "work/diff/synth" / f"{addr:08x}" / hashlib.sha256(text.encode()).hexdigest()[:16]
        if out.is_dir():
            return job, out, None
        if header not in _prepared:
            _prepared[header] = prepare_header(header)
        if _base_ram is None:
            _base_ram = load_baseline_ram(ROOT / "work/diff/ctx/_base.z")
        out.parent.mkdir(parents=True, exist_ok=True)
        tmp = Path(tempfile.mkdtemp(dir=out.parent, prefix=".tmp"))
        generate_for_function(header, src, addr, tmp, _base_ram, prepared=_prepared[header])
        try:
            tmp.rename(out)
        except OSError:  # another process finished the same folder first
            shutil.rmtree(tmp)
        return job, out, None
    except Exception as e:  # reported per function: gt-r9 lists it as ERROR (no contexts)
        return job, None, f"{src}: {e}"

def main():
    if sys.argv[1:] != ["-"]:
        raise SystemExit("usage: synth.py - < list   (lines: 0xADDR source.c; prints 0xADDR source.c folder)")
    jobs = [(int(a, 16), s) for a, s in (line.split() for line in sys.stdin)]
    jobs.sort(key=lambda j: j[1])  # neighbours share a header
    workers = min(len(jobs), int(os.environ.get("DIFF_JOBS") or 4))
    with multiprocessing.Pool(workers) as pool:
        for (addr, src), out, error in pool.imap_unordered(generate_missing, jobs, chunksize=16):
            if error:
                print(f"synth: {error}", file=sys.stderr)
            else:
                print(f"0x{addr:08x} {src} {out}")

if __name__ == "__main__":
    main()
