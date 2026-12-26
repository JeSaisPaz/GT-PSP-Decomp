#!/usr/bin/env python3
"""Build work/diff/argc.txt: callee argument-register counts keyed by runtime VA.
Sources: rewrite header prototypes (authoritative), decompiled C signatures, PSPSDK headers for imports."""
import os
import json, re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LOAD = 0x08804000
OUT = ROOT / "work/diff/argc.txt"

def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    s = re.sub(r"//[^\n]*", " ", s)
    return s

def count_params(text):
    text = text.strip()
    if not text or text == "void":
        return 0
    depth = 0
    n = 1
    for ch in text:
        if ch in "([{<":
            depth += 1
        elif ch in ")]}>":
            depth -= 1
        elif ch == "," and depth == 0:
            n += 1
    return n

SLOTS = {}

def classify_arg_param(p):
    p = p.strip()
    if not p or p == "void":
        return ("void", 0)
    if "..." in p:
        return ("all", 0)
    if "(" in p and "*" in p:
        return ("gpr", 1)
    if "*" in p or "[" in p:
        return ("gpr", 1)
    q = re.sub(r"\b(const|volatile|restrict|register|struct|union|enum)\b", " ", p)
    q = " ".join(q.split())
    type_words = {
        "void", "char", "short", "int", "long", "float", "double", "signed",
        "unsigned", "bool", "_Bool", "size_t", "uintptr_t", "intptr_t",
        "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "uint8_t",
        "int8_t", "uint16_t", "int16_t", "uint32_t", "int32_t", "uint64_t",
        "int64_t", "undefined", "undefined1", "undefined2", "undefined4",
        "undefined8", "uint64"} | {t for t in q.split() if t.startswith("undefined")}
    toks = q.split()
    if len(toks) >= 2 and toks[-1] not in type_words and not toks[-1].startswith("param_"):
        pass
    if len(toks) >= 2 and toks[-1] not in type_words:
        # Drop the declarator name (e.g. "int param_1", "GtFoo self").
        q = " ".join(toks[:-1])
    if q == "float":
        return ("fpr", 1)
    if q in ("double", "long double"):
        return ("all", 0)
    if q in ("u64", "s64", "uint64_t", "int64_t", "long long",
             "signed long long", "unsigned long long", "undefined8", "uint64",
             "SceOff", "SceIores", "SceInt64", "SceUInt64", "SceULong64", "vu64", "vs64"):
        return ("gpr", 2)
    if q in ("u32", "s32", "uint32_t", "int32_t", "u16", "s16", "uint16_t",
             "int16_t", "u8", "s8", "uint8_t", "int8_t", "int", "unsigned",
             "unsigned int", "signed int", "long", "unsigned long", "signed long",
             "short", "unsigned short", "char", "signed char", "unsigned char",
             "bool", "_Bool", "undefined", "undefined4", "undefined2", "undefined1",
             "code", "size_t", "uintptr_t", "intptr_t"):
        return ("gpr", 1)
    if len(q.split()) == 1 and re.match(r"^[A-Za-z_]\w*$", q):
        return ("gpr", 1)
    return ("all", 0)

def slot_mask_params(params_text):
    ps = split_params(params_text)
    if not ps:
        return 0
    gslot = 0
    fslot = 0
    mask = 0
    for p in ps:
        kind, n = classify_arg_param(p)
        if kind == "void":
            continue
        if kind == "all":
            return 0xFFFF
        if kind == "fpr":
            for _ in range(n):
                if fslot < 8:
                    mask |= 1 << (8 + fslot)
                fslot += 1
        else:
            if n == 2:
                if gslot & 1:
                    gslot += 1
                for _ in range(2):
                    if gslot < 8:
                        mask |= 1 << gslot
                    gslot += 1
            else:
                for _ in range(n):
                    if gslot < 8:
                        mask |= 1 << gslot
                    gslot += 1
    return mask

def record_slots(addr, params_text):
    m = slot_mask_params(params_text)
    SLOTS[addr] = SLOTS.get(addr, 0) | m

def parse_decomp():
    argc = {}
    for f in (ROOT / "decomp/c").glob("*.c"):
        try:
            head = f.read_text(errors="ignore")[:4000]
        except OSError:
            continue
        m = re.search(r"EBOOT\s+0x([0-9a-fA-F]+)", head)
        if not m:
            continue
        addr = int(m.group(1), 16)
        head = strip_comments(head)
        m = re.search(r"\b[A-Za-z_]\w*\s*\(([^()]*)\)\s*\{", head, flags=re.S)
        if not m:
            continue
        try:
            argc[LOAD + addr] = count_params(m.group(1))
            record_slots(LOAD + addr, m.group(1))
        except Exception:
            pass
    return argc

def parse_rewrite():
    argc = {}
    for h in sorted((ROOT / "rewrite").glob("*/*.h")):
        text = h.read_text(errors="ignore")
        aliases = {}
        for m in re.finditer(r"#define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)", text):
            name, sym = m.group(1), m.group(2)
            am = re.search(r"([0-9a-fA-F]{8})$", sym)
            if am:
                aliases[name] = LOAD + int(am.group(1), 16)
        stripped = strip_comments(text)
        depth = 0
        for line in stripped.split(";"):
            start_depth = depth
            depth += line.count("{") - line.count("}")
            if start_depth > 0 or depth != 0:
                continue
            line = " ".join(line.split())
            if line.startswith("#") or "(" not in line or ")" not in line:
                continue
            m = re.match(r"^.*?\b([A-Za-z_]\w*)\s*\((.*)\)$", line)
            if not m:
                continue
            name, params = m.group(1), m.group(2)
            target = aliases.get(name)
            if target is not None:
                argc[target] = count_params(params)
                record_slots(target, params)
    return argc

SDK_INC = Path(os.path.expanduser("~/pspdev/psp/sdk/include"))
PSP_BIN = Path(os.path.expanduser("~/pspdev/bin"))

def parse_sdk(imports):
    names = {x["name"]: x["stub_ram"] for x in imports if re.match(r"^[A-Za-z_]\w*$", x.get("name", ""))}
    protos = {}
    for h in sorted(SDK_INC.rglob("*.h")):
        try:
            text = strip_comments(h.read_text(errors="ignore"))
        except OSError:
            continue
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(([^;{}()]*)\)\s*;", text):
            name, params = m.group(1), m.group(2)
            if name in names and name not in protos:
                p = params.strip()
                if p.startswith("void") and p != "void":
                    continue
                protos[name] = (p, h)
    out = {}
    details = {}
    for name, stub in names.items():
        if name in protos:
            p, h = protos[name]
            out[stub] = count_params(p)
            record_slots(stub, p)
            details[name] = (p, h)
    return out, len(names), len(protos), details

def split_params(params):
    params = params.strip()
    if not params or params == "void":
        return []
    out = []
    depth = 0
    cur = ""
    for ch in params:
        if ch in "([{<":
            depth += 1
        elif ch in ")]}>":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out

def struct_names_from_sdk():
    typedefs = set()
    tags = set()
    for h in SDK_INC.rglob("*.h"):
        try:
            t = strip_comments(h.read_text(errors="ignore"))
        except OSError:
            continue
        for m in re.finditer(r"\b(?:struct|union)\s+([A-Za-z_]\w*)\s*\{", t):
            tags.add(m.group(1))
        for m in re.finditer(r"typedef\s+(?:struct|union)\b", t):
            b = t.find("{", m.end())
            semi = t.find(";", m.end())
            if b < 0 or (semi >= 0 and semi < b):
                # typedef struct Tag Alias;
                tm = re.match(r"typedef\s+(?:struct|union)\s+[A-Za-z_]\w*\s+([A-Za-z_]\w*)\s*;", t[m.start():])
                if tm:
                    typedefs.add(tm.group(1))
                continue
            depth = 1
            j = b + 1
            while j < len(t) and depth:
                if t[j] == "{":
                    depth += 1
                elif t[j] == "}":
                    depth -= 1
                j += 1
            if depth:
                continue
            end = t.find(";", j)
            if end < 0:
                continue
            rest = t[j:end].strip()
            mm = re.match(r"([A-Za-z_]\w*)\b", rest)
            if mm:
                typedefs.add(mm.group(1))
        for m in re.finditer(r"typedef\s+(?:struct|union)\s+[A-Za-z_]\w*\s+([A-Za-z_]\w*)\s*;", t):
            typedefs.add(m.group(1))
    return typedefs, tags

def classify_param(p, typedefs, tags):
    if "*" not in p and "[" not in p:
        return ("v", None)
    stars = p.count("*")
    if stars > 1 or "[" in p and stars == 0:
        return ("u", None)
    if "[" in p and any(x in p for x in ("*",)):
        # array of pointers
        return ("u", None)
    base = p.split("*", 1)[0]
    base = re.sub(r"\[[^\]]*\]", " ", base)
    base = re.sub(r"\b(const|volatile|restrict|register)\b", " ", base)
    base = " ".join(base.split())
    if not base:
        return ("u", None)
    m = re.search(r"\b(struct|union)\s+([A-Za-z_]\w*)", base)
    if m:
        tag = m.group(2)
        if tag in tags or True:
            return ("struct", f"{m.group(1)} {tag}")
        return ("u", None)
    if base == "char":
        return ("cstr", None)
    toks = base.split()
    tname = toks[-1]
    if tname in ("void", "int", "short", "long", "float", "double", "unsigned", "signed",
                 "u8", "u16", "u32", "s8", "s16", "s32", "char"):
        return ("u", None)
    if tname in typedefs:
        return ("struct", tname)
    return ("u", None)

def compute_struct_sizes(refs, headers):
    refs = sorted(set(refs))
    if not refs:
        return {}
    import tempfile, subprocess
    tmp = Path(tempfile.mkdtemp(prefix="gt_import_sizes_"))
    cfile = tmp / "sz.c"
    obj = tmp / "sz.o"
    inc_lines = ["#include <psputility.h>"]
    for h in sorted(headers):
        try:
            rel = h.relative_to(SDK_INC)
        except ValueError:
            continue
        inc_lines.append(f"#include <{rel.as_posix()}>")
    sym_to_ref = {}
    lines = inc_lines[:]
    for i, ref in enumerate(refs):
        expr = ref
        sym = f"gt_sz_{i}"
        sym_to_ref[sym] = ref
        lines.append(f"char {sym}[sizeof({expr})];")
    cfile.write_text("\n".join(lines) + "\n")
    try:
        subprocess.run([str(PSP_BIN / "psp-gcc"), "-I", str(SDK_INC), "-c", str(cfile), "-o", str(obj)],
                       check=True, capture_output=True, text=True)
        nm = subprocess.run([str(PSP_BIN / "psp-nm"), "-S", str(obj)], check=True, capture_output=True, text=True).stdout
    except Exception as e:
        print(f"[warn] struct size probe failed: {e}", file=__import__("sys").stderr)
        return {}
    out = {}
    for line in nm.splitlines():
        parts = line.split()
        if len(parts) >= 4 and parts[3] in sym_to_ref:
            size = int(parts[1], 16)
            if size > 0:
                out[sym_to_ref[parts[3]]] = size
    return out

def build_import_specs(imports, argc_map, details):
    typedefs, tags = struct_names_from_sdk()
    parsed = {}
    refs = set()
    headers = set()
    for name, (params, h) in details.items():
        ps = split_params(params)
        spec = []
        for p in ps:
            kind, ref = classify_param(p, typedefs, tags)
            spec.append((kind, ref))
            if kind == "struct":
                refs.add(ref)
                headers.add(h)
        parsed[name] = spec
    sizes = compute_struct_sizes(refs, headers)
    lines = []
    for x in sorted(imports, key=lambda e: e["stub_ram"]):
        stub = x["stub_ram"]
        name = x.get("name", "")
        if name in parsed:
            # one token per argument register (o32): floats go to FPRs and take no slot,
            # 64-bit values take an even/odd pair; "-" marks the skipped padding register
            toks = []
            for p, (kind, ref) in zip(split_params(details[name][0]), parsed[name]):
                reg_kind, width = classify_arg_param(p)
                if reg_kind == "fpr":
                    continue
                if width == 2:
                    if len(toks) % 2:
                        toks.append("-")
                    toks += ["v", "v"]
                elif kind == "v":
                    toks.append("v")
                elif kind == "cstr":
                    toks.append("c")
                elif kind == "struct" and ref in sizes:
                    toks.append(f"s:{sizes[ref]}")
                else:
                    toks.append("u")
            argc_map[stub] = len(toks)
            lines.append(f"0x{stub:08x} {len(toks)}" + ((" " + " ".join(toks)) if toks else ""))
        else:
            argc = argc_map.get(stub, 4)
            argc = max(0, min(4, argc))
            toks = ["u"] * argc
            lines.append(f"0x{stub:08x} {argc}" + ((" " + " ".join(toks)) if toks else ""))
    out = ROOT / "work/diff/import_args.txt"
    out.write_text("\n".join(lines) + "\n")
    print(f"import_args: {len(lines)} imports, structs={len(sizes)}/{len(refs)} -> {out}")

def main():
    imports = json.loads((ROOT / "tools/trace/imports.json").read_text())
    a = parse_decomp()
    n_dec = len(a)
    a.update(parse_rewrite())
    n_rw = len(a)
    sdk, n_imp_names, n_sdk, sdk_details = parse_sdk(imports)
    a.update(sdk)
    build_import_specs(imports, a, sdk_details)
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with OUT.open("w") as f:
        for k in sorted(a):
            f.write(f"0x{k:08x} {a[k]}\n")
    slots_out = ROOT / "work/diff/argslots.txt"
    with slots_out.open("w") as f:
        for k in sorted(SLOTS):
            f.write(f"0x{k:08x} {SLOTS[k]:04x}\n")
    print(f"argslots: {len(SLOTS)} entries -> {slots_out}")
    # symbol name -> runtime address (for header macros naming thunks etc.)
    names = json.loads((ROOT / "decomp/names.json").read_text())
    sym = {}
    for addr_hex, v in names.items():
        name = v.get("name")
        if not name:
            continue
        try:
            addr = int(addr_hex, 16)
        except ValueError:
            continue
        if name not in sym or addr < sym[name] - LOAD:
            sym[name] = addr + LOAD
    sym_out = ROOT / "work/diff/symmap.txt"
    with sym_out.open("w") as f:
        for name in sorted(sym):
            f.write(f"{name} 0x{sym[name]:08x}\n")
    # rewrite symbol name -> runtime VA (sibling functions and addressed prototypes)
    rsym = {}
    for c in sorted((ROOT / "rewrite").glob("*/*.c")):
        text = c.read_text(errors="ignore")
        m = re.search(r"EBOOT\s+(?:0x)?([0-9a-fA-F]{8})", text)
        if not m:
            m = re.search(r"^\s*/\*[^0-9]*(?:EBOOT\s+)?0x([0-9a-fA-F]{8})", text)
        if m:
            rsym[c.stem] = LOAD + int(m.group(1), 16)
    for h in sorted((ROOT / "rewrite").glob("*/*.h")):
        text = strip_comments(h.read_text(errors="ignore")) if False else h.read_text(errors="ignore")
        # prototypes with trailing address comment (keep comments for this pass); per-line
        pat = re.compile(r"\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*;\s*/\*[^*]*?0x([0-9a-fA-F]{4,8})\b")
        for line in text.splitlines():
            for m in pat.finditer(line):
                rsym.setdefault(m.group(1), LOAD + int(m.group(2), 16))
        for m in re.finditer(r"#define\s+([A-Za-z_]\w*)\s+([A-Za-z_]\w*)", text):
            name, symbol = m.group(1), m.group(2)
            if symbol in sym:
                rsym.setdefault(name, sym[symbol])
    # helper aliases derived from decompiled original call sites
    ct = (ROOT / "decomp/c/002a9b10_FUN_002a9b10.c")
    if ct.exists():
        text = ct.read_text(errors="ignore")
        starts = list(re.finditer(r"\bcase\s+(0x[0-9a-fA-F]+|\d+)\s*:", text))
        for i, m in enumerate(starts):
            n = int(m.group(1), 0)
            end = starts[i + 1].start() if i + 1 < len(starts) else len(text)
            body = text[m.end():end]
            fm = re.search(r"uVar2\s*=\s*(FUN_[0-9a-fA-F]{8})\s*\(", body)
            if fm is None:
                fm = re.search(r"return\s+(FUN_[0-9a-fA-F]{8})\s*\(", body)
            if fm:
                rsym[f"gt_ctor_{n:02x}"] = LOAD + int(fm.group(1)[4:], 16)
    rsym.setdefault("gt_symbol_vec_assign", LOAD + 0x00271d88)
    rs_out = ROOT / "work/diff/rewrite_syms.txt"
    with rs_out.open("w") as f:
        for name in sorted(rsym):
            f.write(f"{name} 0x{rsym[name]:08x}\n")
    print(f"argc entries: decomp={n_dec} after_rewrite={n_rw} sdk={len(sdk)}/{n_imp_names} imports, total={len(a)} -> {OUT}; symmap={len(sym)}; rewrite_syms={len(rsym)} -> {rs_out}")

if __name__ == "__main__":
    main()
