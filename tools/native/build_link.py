#!/usr/bin/env python3
"""G2 rewrite link of the native x64 build.

  1. compile  every canonical file of config/link_manifest.tsv with gcc -m64 (check.sh's warning set,
              -fno-strict-aliasing, non-PIE, fat LTO objects) through a generated build.ninja: parallel
              (-j <= 4, inside tools/heavy.sh), incremental, keeps going; failures are collected.
              Import-stub addresses are not compiled: tools/native/imports.json shims replace them.
  2. scan     nm over the objects: definitions, references, the canonical symbol of each address.
  3. resolve  every referenced symbol: defined by a canonical object; EBOOT data -> absolute guest
              address (0x08804000 + ELF VA); call symbols -> alias of the canonical definition at that
              address; import stubs -> the gen_callee_<stub> shim. The rest is bucketed by kind.
  4. generate gen/gt_native_aliases.ld (PROVIDE lines), gen/gt_native_fn_table.S (guest->native table
              for runtime/native/gt_native_fn.h), gen/link.rsp; optional trap stubs.
  5. link     runtime/native's gt_native with GT_NATIVE_REWRITE_LINK=ON and the response file.
  6. gates    prototype gate (tools/native/proto_gate.py) and an -flto -Werror=lto-type-mismatch link.

Outputs: build/native-g2/link/{obj,gen,cmake,report}/, report/summary.json, report/*.tsv.
"""
import argparse
import json
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import scan_cache  # noqa: E402

LOAD_BASE = 0x08804000
HEAVY = ROOT / "tools/heavy.sh"
WARNINGS = ("-Wall -Wextra -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition "
            "-Wpointer-to-int-cast -Wint-to-pointer-cast -Wstrict-aliasing=2 -Wcast-align=strict")
# -g1: function names and line tables, so gt_native's crash report symbolizes (addr2line).
# The rest takes the C for what it is, machine code: an address may be the sum of an integer and a pointer (gcc's
# points-to analysis deletes stores through one), s32 sums wrap, and the declared size of an array is a guess.
MACHINE = ("-fno-strict-aliasing -fno-delete-null-pointer-checks -fno-tree-pta -fwrapv "
           "-fno-aggressive-loop-optimizations")
CFLAGS = f"-m64 -std=gnu89 -O2 -g1 {MACHINE} -fno-pie -flto -ffat-lto-objects {WARNINGS}"
ADDR_RE = re.compile(r"_([0-9a-fA-F]{8})$")


def log(msg):
    print(f"[build_link] {msg}", flush=True)


# ---------------------------------------------------------------- inputs
def read_manifest(path):
    rows = []
    for line in Path(path).read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        addr, src, *_ = line.split("\t")
        rows.append((int(addr, 16), src))
    return rows


def read_elf_layout(path):
    """Executable sections and PT_LOAD extent of the EBOOT, in ELF VAs."""
    data = Path(path).read_bytes()
    (phoff, shoff) = struct.unpack_from("<II", data, 28)
    phentsize, phnum, shentsize, shnum, shstrndx = struct.unpack_from("<HHHHH", data, 42)
    image = []
    for i in range(phnum):
        ptype, _off, vaddr, _pa, _fsz, memsz = struct.unpack_from("<IIIIII", data, phoff + i * phentsize)
        if ptype == 1:
            image.append((vaddr, vaddr + memsz))
    sections = []
    for i in range(shnum):
        sections.append(struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize))
    strtab_off = sections[shstrndx][4]
    code = []
    for name, _type, flags, addr, _off, size, *_ in sections:
        if flags & 0x2 and flags & 0x4 and size:
            end = data.index(b"\0", strtab_off + name)
            code.append((addr, addr + size, data[strtab_off + name:end].decode()))
    return code, image


# ---------------------------------------------------------------- compile
def object_path(out, src):
    rel = Path(src).relative_to("rewrite")
    return out / "obj" / rel.with_suffix(".o")


def seed(out, base):
    """Starts `out` from another finished build of any worktree of this repository: its objects as hard links, and
    only the sources that differ from its commit are compiled. Every path in the commands goes through out/src."""
    commit = base / "COMMIT"
    if (out / ".ninja_log").exists() or not commit.exists():
        return
    git = ["git", "-C", str(ROOT)]
    changed = subprocess.run([*git, "diff", "-z", "--name-only", commit.read_text().strip(), "--", "rewrite"],
                             capture_output=True, text=True, check=True).stdout.split("\0")
    tracked = subprocess.run([*git, "ls-files", "-z", "rewrite"], capture_output=True, text=True, check=True).stdout.split("\0")
    subprocess.run(["cp", "-rl", str(base / "obj"), str(out)], check=True)
    for name in (".ninja_log", ".ninja_deps"):
        shutil.copy(base / name, out / name)
    differs = set(changed)
    for name in tracked:
        if name and (ROOT / name).exists():
            os.utime(ROOT / name, None if name in differs else (946684800, 946684800))
    log(f"started from {base}: {len(differs) - 1} sources differ")


def write_ninja(out, units, auto_var_init=None):
    link = out / "src"
    if not link.is_symlink() or link.resolve() != ROOT:
        link.unlink(missing_ok=True)
        link.symlink_to(ROOT)
    cflags = CFLAGS
    if auto_var_init:
        cflags += f" -ftrivial-auto-var-init={auto_var_init}"
    lines = [
        "ninja_required_version = 1.5",
        f"cflags = {cflags} -Isrc/rewrite/include",
        "rule cc",
        # rm first: a file that stops compiling must not leave a stale object behind, and an object may be
        # shared with the build it was seeded from.
        "  command = rm -f $out $out.aux.gz $out.log && gcc $cflags -MMD -MF $out.d -aux-info $out.aux -c $in -o $out"
        " 2> $out.log; rc=$$?; gzip -1 -f $out.aux 2>/dev/null; exit $$rc",
        "  depfile = $out.d",
        "  deps = gcc",
        "  description = CC $in",
        "",
    ]
    for u in units:
        lines.append(f"build {u['obj'].relative_to(out)}: cc src/{u['src']}")
    lines.append("")
    (out / "build.ninja").write_text("\n".join(lines))


def run_ninja(out, jobs):
    log(f"compiling {jobs} jobs (tools/heavy.sh ninja -k 0), log in {out / 'ninja.log.txt'}")
    t0 = time.time()
    with open(out / "ninja.log.txt", "w") as f:
        rc = subprocess.call([str(HEAVY), "ninja", "-C", str(out), "-j", str(jobs), "-k", "0"],
                             stdout=f, stderr=subprocess.STDOUT, env=dict(os.environ, JOBS=str(jobs)))
    log(f"compile step finished rc={rc} in {time.time() - t0:.0f}s")


def collect_compile_status(units):
    failed, warned = [], []
    for u in units:
        logf = Path(str(u["obj"]) + ".log")
        text = logf.read_text(errors="replace") if logf.exists() else ""
        if not u["obj"].exists():
            first = next((l for l in text.splitlines() if "error" in l), text.strip().splitlines()[-1:] or [""])
            failed.append((u, first if isinstance(first, str) else first[0]))
        elif "warning:" in text:
            first = next(l for l in text.splitlines() if "warning:" in l)
            warned.append((u, first))
    return failed, warned


# ---------------------------------------------------------------- scan
def _nm(items):
    paths = [obj for obj, _ in items]
    res = subprocess.run(["nm", "-A", "-P"] + paths, capture_output=True, text=True)
    out = {}
    for line in res.stdout.splitlines():
        head, _, rest = line.partition(": ")
        parts = rest.split()
        if len(parts) < 2:
            continue
        name, typ = parts[0], parts[1]
        d, u = out.setdefault(head, ({}, set()))
        if typ == "U":
            u.add(name)
        elif typ.isupper() or typ in ("w", "v"):
            d[name] = typ
    return out


def nm_scan(objs, cache, jobs):
    """{obj: (defined{name: type}, undefined set)} for global symbols."""
    result = {}
    for part in scan_cache.by_folder(_nm, [(o, None) for o in objs], cache, jobs):
        result.update(part)
    return result


def host_symbols():
    """Dynamic symbols exported by libc/libm/libstdc++/libgcc_s: a rewrite definition with such a
    name would interpose them for the whole process."""
    names = set()
    for lib in ("libc.so.6", "libm.so.6", "libstdc++.so.6", "libgcc_s.so.1"):
        path = subprocess.run(["gcc", f"-print-file-name={lib}"], capture_output=True, text=True).stdout.strip()
        if not path or not Path(path).exists():
            continue
        res = subprocess.run(["nm", "-D", "--defined-only", path], capture_output=True, text=True)
        for line in res.stdout.splitlines():
            parts = line.split()
            if len(parts) >= 3:
                names.add(parts[2].split("@")[0])
    return names


def header_name_addresses():
    """Named symbols whose EBOOT address a rewrite header states, either as a trailing comment on the
    declaration ('void gt_holder_assign(void *dst_slot, void *object);  /* 0x257ad8 */' in adhoc.h) or
    as a macro to an address-suffixed name ('#define gt_hvalue_assign FUN_00257ad8' in gtgarage.h; race.h
    declares the same helper without it). Returns {name: [(header folder, addr, form)]}; uncertain
    comments ('0x...?') are skipped. Names are folder-local: gtvol.h's gt_alloc is FUN_00311490, adhoc.h's
    is 0x257c20, so a reference is resolved from the headers of the folders that reference it."""
    found = defaultdict(list)
    # One declaration per line: "<decl>;  /* 0xADDR ...". Matching across lines let a macro's "(...)"
    # swallow the next declaration.
    comment = re.compile(r"^\s*(?!#|typedef\b|return\b)([^;/{}#]*?)\s*;\s*/\*\s*0x([0-9a-fA-F]{1,8})(\?)?")
    define = re.compile(r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+[A-Za-z_]\w*?_([0-9a-fA-F]{8})\s*(?:/[*/].*)?$")
    for h in sorted((ROOT / "rewrite").rglob("*.h")):
        folder = h.parent.name
        for line in h.read_text(errors="replace").splitlines():
            m = define.match(line)
            if m:
                found[m.group(1)].append((folder, int(m.group(2), 16), "define"))
                continue
            m = comment.match(line)
            if not m or m.group(3):
                continue
            decl = m.group(1)
            # A prototype or an extern object; struct members ("u32 count;  /* 0x0c */") carry offsets.
            if "(" in decl and "(*" not in decl:
                n = re.search(r"([A-Za-z_]\w*)\s*\(", decl)
            elif decl.startswith("extern"):
                n = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*$", decl)
            else:
                n = None
            if n:
                found[n.group(1)].append((folder, int(m.group(2), 16), "comment"))
    return found


def header_address_for(entries, ref_folders):
    """Address of a referenced name from header entries, or (None, reason). A macro never produces a
    reference to its own name, so declarations (comment form) decide; macros are the fallback."""
    for form in ("comment", "define"):
        cand = [(f, a) for f, a, k in entries if k == form]
        if not cand:
            continue
        local = {a for f, a in cand if f in ref_folders or f == "include"}
        if len(local) == 1:
            return next(iter(local)), None
        every = {a for _f, a in cand}
        if len(every) == 1:
            return next(iter(every)), None
        return None, f"{form} addresses {' '.join(f'0x{a:x}' for a in sorted(every))}"
    return None, None


def read_symbol_map(path):
    """config/native_symbol_map.tsv: {name: (elf_va, evidence)}."""
    out = {}
    if not Path(path).exists():
        return out
    for line in Path(path).read_text().splitlines():
        if not line or line.startswith("#") or line.startswith("name\t"):
            continue
        name, va, evidence = (line.split("\t") + ["", ""])[:3]
        out[name] = (int(va, 16), evidence)
    return out


def runtime_native_symbols():
    """C functions the native host exports to the rewrite (runtime/native/gt_native_hle.h: gt_native_poll,
    gt_native_k0, ...; rewrite/include/gt_fpu.h: gt_vfpu_c_dot, ...): defined by gt_native itself, never trapped."""
    src = "".join((ROOT / p).read_text(errors="replace")
                  for p in ("runtime/native/gt_native_hle.h", "rewrite/include/gt_fpu.h"))
    # race_hooks.c is part of the image and of a linked game; the rewrite reads its variables.
    values = re.findall(r"^uint32_t (gt_\w+);", (ROOT / "runtime/native/race_hooks.c").read_text(), re.M)
    return set(re.findall(r"^[A-Za-z_][\w\s\*]*?\b(gt_native_\w+|gt_vfpu_c_\w+)\s*\(", src, re.M)) | set(values)


def runtime_adhoc_symbols():
    """C functions runtime/adhoc/gtts_redirect_readable.cpp supplies to the readable adhoc VM."""
    src = (ROOT / "runtime/adhoc/gtts_redirect_readable.cpp").read_text(errors="replace")
    return set(re.findall(r"^[A-Za-z_][\w\s\*]*?\b(gt_\w+)\s*\([^;{]*\)\s*\{", src, re.M))


# ---------------------------------------------------------------- resolve
def resolve(args, units, scan, code_ranges, image, imports, func_names, symbol_map):
    in_code = lambda a: any(lo <= a < hi for lo, hi, _ in code_ranges)
    in_image = lambda a: any(lo <= a < hi for lo, hi in image)
    stub_lo = min(imports) if imports else 0
    stub_hi = max(imports) + 8 if imports else 0
    defined = defaultdict(list)
    for obj, (defs, _u) in scan.items():
        for name in defs:
            defined[name].append(obj)
    canon = {}       # addr -> canonical symbol
    canon_issues = []
    by_addr = {}
    for u in units:
        if u["kind"] != "func":
            continue
        by_addr[u["addr"]] = u
        if str(u["obj"]) not in scan:
            continue
        funcs = [n for n, t in scan[str(u["obj"])][0].items() if t in ("T", "W")]
        if not funcs:
            canon_issues.append(("no-global-function", u, ""))
            continue
        suffixed = [n for n in funcs if ADDR_RE.search(n) and int(ADDR_RE.search(n).group(1), 16) == u["addr"]]
        pick = suffixed[0] if len(suffixed) == 1 else (funcs[0] if len(funcs) == 1 else None)
        if pick is None:
            stem = Path(u["src"]).stem
            pick = stem if stem in funcs else sorted(funcs)[0]
            canon_issues.append(("several-global-functions", u, " ".join(sorted(funcs))))
        canon[u["addr"]] = pick
    referenced = defaultdict(set)
    for obj, (_d, und) in scan.items():
        for name in und:
            referenced[name].add(obj)
    host = host_symbols()
    native_rt = runtime_native_symbols()
    adhoc_rt = runtime_adhoc_symbols()
    header_addr = header_name_addresses()
    comment_conflicts = []
    shim_names = {i["symbol"] for i in imports.values()}
    import_by_name = {i["row"]["name"]: i["symbol"] for i in imports.values()}
    provides, unresolved, resolved_kinds = {}, [], Counter()
    comment_aliases, code_data = [], []
    for name in sorted(referenced):
        if name in defined:
            resolved_kinds["defined by a canonical object"] += 1
            continue
        if name in shim_names:
            resolved_kinds["import shim (direct)"] += 1
            continue
        if name in native_rt:
            resolved_kinds["native host (runtime/native/gt_native_hle.h)"] += 1
            continue
        m = ADDR_RE.search(name)
        is_func = name in func_names
        refs = len(referenced[name])
        if m:
            addr = int(m.group(1), 16)
            if stub_lo <= addr < stub_hi:
                imp = imports.get(addr)
                if imp:
                    provides[name] = imp["symbol"]
                    resolved_kinds["import stub alias -> shim"] += 1
                else:
                    unresolved.append(("stub-range-not-an-import", name, addr, refs))
                continue
            if in_code(addr):
                if not is_func:
                    # Data name on a code address: the guest address of the loaded .text bytes until
                    # classify_code_data() decides whether the uses take a function's address.
                    provides[name] = f"0x{LOAD_BASE + addr:08x}"
                    code_data.append((name, addr))
                    continue
                if addr in canon:
                    provides[name] = canon[addr]
                    resolved_kinds["call alias -> canonical definition"] += 1
                elif addr in by_addr:
                    unresolved.append(("callee-canonical-failed-to-compile", name, addr, refs))
                else:
                    unresolved.append(("callee-address-has-no-canonical-function", name, addr, refs))
                continue
            if is_func:
                unresolved.append(("function-symbol-at-data-address", name, addr, refs))
                continue
            if in_image(addr):
                provides[name] = f"0x{LOAD_BASE + addr:08x}"
                resolved_kinds["EBOOT data (absolute guest address)"] += 1
            else:
                unresolved.append(("data-address-outside-eboot-image", name, addr, refs))
            continue
        if name in import_by_name:
            provides[name] = import_by_name[name]
            resolved_kinds["import by SDK name -> shim"] += 1
            continue
        source = None
        if name in symbol_map:
            caddr, source = symbol_map[name][0], "config/native_symbol_map.tsv"
        else:
            ref_folders = {Path(o).parent.name for o in referenced[name]}
            caddr, why = header_address_for(header_addr.get(name, []), ref_folders)
            if why:
                comment_conflicts.append((name, why))
            if caddr is not None:
                source = "header address (comment or #define)"
        if caddr is not None:
            if is_func and caddr in canon:
                provides[name] = canon[caddr]
                resolved_kinds[f"named call -> canonical via {source}"] += 1
                comment_aliases.append((name, caddr, canon[caddr]))
                continue
            if is_func and caddr in imports:
                provides[name] = imports[caddr]["symbol"]
                resolved_kinds[f"named call -> import shim via {source}"] += 1
                comment_aliases.append((name, caddr, imports[caddr]["symbol"]))
                continue
            if not is_func and in_image(caddr) and not in_code(caddr):
                provides[name] = f"0x{LOAD_BASE + caddr:08x}"
                resolved_kinds[f"named data -> guest address via {source}"] += 1
                comment_aliases.append((name, caddr, provides[name]))
                continue
        if name in adhoc_rt:
            unresolved.append(("runtime-adhoc-helper (runtime/adhoc/gtts_redirect_readable.cpp)", name,
                               caddr, refs))
        elif name in host:
            resolved_kinds["host library (libc/libm)"] += 1
        else:
            unresolved.append(("named-symbol-without-definition", name, None, refs))
    duplicates = {n: objs for n, objs in defined.items() if len(objs) > 1}
    collisions = sorted(n for n in defined if n in host)
    eboot_data_defs = sorted(n for n, objs in defined.items()
                             if ADDR_RE.search(n) and scan[objs[0]][0][n] not in ("T", "W"))
    # A second native function for an address that already has a canonical one.
    second_defs = sorted((n, int(ADDR_RE.search(n).group(1), 16), objs[0]) for n, objs in defined.items()
                         if ADDR_RE.search(n) and scan[objs[0]][0][n] in ("T", "W")
                         and canon.get(int(ADDR_RE.search(n).group(1), 16), n) != n)
    return dict(canon=canon, canon_issues=canon_issues, provides=provides, unresolved=unresolved,
                resolved_kinds=resolved_kinds, duplicates=duplicates, collisions=collisions,
                eboot_data_defs=eboot_data_defs, referenced=referenced, second_defs=second_defs,
                comment_aliases=comment_aliases, comment_conflicts=comment_conflicts, code_data=code_data)


# ---------------------------------------------------------------- code addresses named as data
def _operands(text):
    depth, cur, out = 0, [], []
    for ch in text:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur:
        out.append("".join(cur).strip())
    return out


def _code_uses(job):
    """objdump/readelf one object: [(symbol, use, addend)] for relocations against the given symbols.
    use: addr (address constant, lea, pointer stored in data), call (call/jmp target), read, write."""
    obj, names = job
    names = set(names)
    out = []
    dis = subprocess.run(["objdump", "-dr", "-w", "--no-show-raw-insn", obj], capture_output=True, text=True).stdout
    for line in dis.splitlines():
        m = re.search(r"\t[0-9a-f]+: (R_X86_64_\w+)\t([A-Za-z_]\w*)([+-]0x[0-9a-f]+)?$", line)
        if not m or m.group(2) not in names:
            continue
        rtype, sym, add = m.group(1), m.group(2), int(m.group(3) or "0", 16)
        insn = line.split("\t")[1].strip() if line.count("\t") >= 2 else ""
        mnem, _, ops_text = insn.partition(" ")
        ops = _operands(ops_text.split("#")[0].strip())
        if rtype == "R_X86_64_PLT32" or mnem.startswith(("call", "jmp")):
            out.append((sym, "call", 0))
            continue
        if rtype == "R_X86_64_PC32":
            add += 4  # displacement to the end of the instruction (no immediates in these forms)
        # the operand that carries the relocation: "$0x0" (immediate), "0x0(%rip)" or "0x0(,%rax,4)" (memory)
        idx = next((i for i, o in enumerate(ops) if o.startswith("$0x0") or o.startswith("0x0")), None)
        op = ops[idx] if idx is not None else ""
        if mnem.startswith("lea") or op.startswith("$"):
            out.append((sym, "addr", add))
        elif mnem.startswith(("cmp", "test", "ucomi", "comi", "bt", "push")) or idx != len(ops) - 1:
            out.append((sym, "read", add))
        else:
            out.append((sym, "write", add))
    rel = subprocess.run(["readelf", "-rW", obj], capture_output=True, text=True).stdout
    section = ""
    for line in rel.splitlines():
        s = re.match(r"Relocation section '([^']+)'", line)
        if s:
            section = s.group(1)
            continue
        if section.startswith(".rela.text") or not section:
            continue
        parts = line.split()
        if len(parts) >= 5 and parts[4] in names:
            add = int(parts[6], 16) * (-1 if parts[5] == "-" else 1) if len(parts) >= 7 else 0
            out.append((parts[4], "addr", add))
    return out


def classify_code_data(code_data, referenced, canon, jobs):
    """Data-named symbols on code addresses: (a) address taken or called -> the native function of
    that address; (b) instruction word read or written -> cluster-1 bug, kept at the guest address."""
    by_obj = defaultdict(list)
    for name, _addr in code_data:
        for obj in referenced[name]:
            by_obj[obj].append(name)
    uses = defaultdict(Counter)
    offsets = defaultdict(set)
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for res in ex.map(_code_uses, list(by_obj.items())):
            for sym, use, add in res:
                uses[sym][use] += 1
                if add:
                    offsets[sym].add(add)
    rows = []
    for name, addr in code_data:
        u = uses[name]
        taken, value = u["addr"] + u["call"], u["read"] + u["write"]
        if taken and offsets[name]:
            cat = "a-address-with-offset"
        elif taken and addr not in canon:
            cat = "a-address-of-non-entry"
        elif taken and value:
            cat = "a+b-mixed"
        elif taken:
            cat = "a-function-address"
        elif value:
            cat = "b-instruction-word-value"
        else:
            cat = "unused-in-machine-code"
        rows.append((name, addr, cat, dict(u), sorted(offsets[name]), len(referenced[name])))
    return rows


def write_missing_functions(path, entries, recomp_csv):
    """Code addresses the link needs but no canonical rewrite provides: where each sits relative to the
    Ghidra function ranges (decomp/functions.jsonl) and whether the recompiled build knows it as a function.
    entries: [(addr, symbol, need)] with need 'call' (unresolved call target) or 'pointer' (address taken).
    Without the Ghidra export, which is not published, there is no report."""
    import bisect
    fns = {}
    ranges = ROOT / "decomp/functions.jsonl"
    if not ranges.exists():
        return None
    for line in ranges.read_text().splitlines():
        rec = json.loads(line)
        fns[int(rec["addr"], 16)] = (rec["name"], rec["size"])
    starts = sorted(fns)
    recomp = {}
    if Path(recomp_csv).exists():
        for line in Path(recomp_csv).read_text().splitlines()[1:]:
            parts = line.split(",")
            recomp[int(parts[1], 16) - LOAD_BASE] = parts[-1]
    counts = Counter()
    with open(path, "w") as f:
        f.write("address\tsymbol\tneed\tshape\tghidra context\trecompiled build seed\n")
        for addr, sym, need in sorted(entries):
            i = bisect.bisect_right(starts, addr) - 1
            s = starts[i]
            name, size = fns[s]
            if addr == s:
                shape, ctx = "ghidra-function-without-rewrite", name
            elif addr < s + size:
                shape, ctx = "mid-function-label", f"{name}@0x{s:x}+0x{addr - s:x}"
            else:
                nxt = starts[i + 1] if i + 1 < len(starts) else s + size
                shape, ctx = "function-start-ghidra-missed", f"after {name}@0x{s:x} (ends 0x{s + size:x}, next 0x{nxt:x})"
            counts[(need, shape)] += 1
            f.write(f"0x{addr:08x}\t{sym}\t{need}\t{shape}\t{ctx}\t{recomp.get(addr, '')}\n")
    return {f"{n}:{s}": c for (n, s), c in counts.most_common()}


# ---------------------------------------------------------------- generate
def write_aliases(path, provides):
    lines = ["/* Generated by tools/native/build_link.py: EBOOT data at guest addresses (0x08804000 + ELF VA),",
             "   call symbols aliased to the canonical definition of their address, import stubs to shims. */"]
    for name in sorted(provides):
        lines.append(f"PROVIDE({name} = {provides[name]});")
    path.write_text("\n".join(lines) + "\n")


def write_fn_table(path, canon, imports, traps, sigs):
    """traps: {addr: trap symbol} for code addresses without a canonical function (--trap-unresolved), so
    the HLE sees their guest address (thread entries, callbacks) and a call aborts with the name. sigs:
    {symbol: signature} for the recompiled-code bridge."""
    entries = sorted([(LOAD_BASE + a, s) for a, s in canon.items()] +
                     [(LOAD_BASE + a, i["symbol"]) for a, i in imports.items()] +
                     [(LOAD_BASE + a, s) for a, s in traps.items() if a not in canon and a not in imports])
    trap_symbols = set(traps.values()) - set(canon.values())
    texts = [("!" if sym in trap_symbols else "") + sigs.get(sym, "") for _va, sym in entries]
    offset, blob = {}, []
    for t in sorted(set(texts)):
        offset[t] = sum(len(b) + 1 for b in blob)
        blob.append(t)
    lines = ["/* Generated by tools/native/build_link.py: guest->native table (runtime/native/gt_native_fn.h). */",
             '\t.section .rodata.gt_native_fn_table,"a"', "\t.balign 8", "\t.globl gt_native_fn_table",
             "gt_native_fn_table:"]
    for (va, sym), text in zip(entries, texts):
        lines.append(f"\t.long 0x{va:08x}, 0\n\t.quad {sym}\n\t.quad gt_native_fn_sigs+{offset[text]}")
    lines += ["\t.globl gt_native_fn_table_count", "\t.balign 8", "gt_native_fn_table_count:",
              f"\t.quad {len(entries)}", "gt_native_fn_sigs:"] + [f'\t.asciz "{t}"' for t in blob] + ['\t.section .note.GNU-stack,"",@progbits', ""]
    path.write_text("\n".join(lines))
    return len(entries)


def write_traps(path, names):
    """Trap stubs: a native call to code without a rewrite stops the guest by name
    (gt_native_trap, runtime/native/native_host.cpp) and the run ends normally."""
    lines = ["/* Generated by tools/native/build_link.py --trap-unresolved. */",
             "void gt_native_trap(const char *symbol);"]
    for n in names:
        lines.append(f"void {n}(void);\nvoid {n}(void) {{ gt_native_trap(\"{n}\"); }}")
    path.write_text("\n".join(lines) + "\n")


# ---------------------------------------------------------------- link
def cmake_link(args, out, rsp, extra_flags=None, output=None):
    bdir = out / "cmake"
    cfg = ["cmake", "-S", str(ROOT / "runtime/native"), "-B", str(bdir), "-G", "Ninja",
           "-DGT_NATIVE_REWRITE_LINK=ON", f"-DGT_NATIVE_LINK_RSP={rsp}", f"-DGT_REPO_ROOT={ROOT}",
           f"-DGT_RECOMP_OBJ={args.recomp_obj}", "-DCMAKE_C_FLAGS=-g1", "-DCMAKE_CXX_FLAGS=-g1"]
    # Once configured, ninja reruns cmake itself when a CMake input changes.
    configured = bdir / "configured_with"
    if not configured.exists() or configured.read_text() != repr(cfg):
        if subprocess.call(cfg, stdout=subprocess.DEVNULL) != 0:
            raise SystemExit("cmake configure failed")
        configured.write_text(repr(cfg))
    exe = bdir / "gt_native"
    if exe.exists():
        exe.unlink()  # the response file's objects are not tracked: always relink
    res = subprocess.run([str(HEAVY), "cmake", "--build", str(bdir), "--target", "gt_native", "-j", str(args.jobs)],
                         capture_output=True, text=True)
    return res.returncode, res.stdout + res.stderr, exe


def link_errors(text):
    und = Counter(re.findall(r"undefined reference to [`']([^'`]+)'", text))
    mul = Counter(re.findall(r"multiple definition of [`']([^'`]+)'", text))
    return und, mul


def lto_link(args, out, rsp):
    """Re-runs gt_native's final link command as an LTO link with -Werror=lto-type-mismatch. The LTO
    linker compares declarations by symbol name only: call symbols aliased by the linker script are
    invisible to it (proto_gate.py covers those)."""
    bdir = out / "cmake"
    cmds = subprocess.run(["ninja", "-C", str(bdir), "-t", "commands", "gt_native"], capture_output=True,
                          text=True).stdout.strip().splitlines()
    link_cmd = cmds[-1]
    lto_rsp = out / "gen/link_lto.rsp"
    lto_rsp.write_text("".join(l for l in rsp.read_text().splitlines(True) if l.strip() != "-fno-lto"))
    exe = out / "gt_native_lto"
    if f"@{rsp}" not in link_cmd or " -o gt_native " not in link_cmd:
        raise SystemExit(f"unexpected gt_native link command: {link_cmd}")
    cmd = link_cmd.replace(f"@{rsp}", f"@{lto_rsp}").replace(
        " -o gt_native ", f" -o {exe} -flto={args.jobs} -Werror=lto-type-mismatch ")
    log("LTO link attempt (-flto -Werror=lto-type-mismatch)")
    t0 = time.time()
    res = subprocess.run([str(HEAVY), "bash", "-c", f"cd {shlex.quote(str(bdir))} && {cmd}"],
                         capture_output=True, text=True)
    text = res.stdout + res.stderr
    (out / "report/lto_link.log").write_text(text)
    # error: type of 'f' does not match original declaration [-Werror=lto-type-mismatch]
    #   note: <reason>   (return value type mismatch, type of parameter N mismatch, ...)
    rows, cur = [], None
    for line in text.splitlines():
        m = re.search(r"(?:warning|error): (?:type of|variable) [‘'`]([^’'`]+)[’'`] .*\[-W(?:error=)?(lto-type-mismatch|odr)\]",
                      line)
        if m:
            cur = [m.group(1), line.split(": ")[0], ""]
            rows.append(cur)
            continue
        n = re.search(r": note: (.*)$", line)
        if cur is not None and n and not cur[2] and "previously declared" not in n.group(1):
            cur[2] = re.sub(r"[‘'`][^’'`]*[’'`]", "X", n.group(1)).strip()
    with open(out / "report/lto_type_mismatches.tsv", "w") as f:
        f.write("symbol\tdeclaration site\tfirst note\n")
        for sym, site, note in rows:
            f.write(f"{sym}\t{site}\t{note}\n")
    kinds = Counter(note or "(no note)" for _s, _site, note in rows)
    symbols = len({r[0] for r in rows})
    log(f"LTO link rc={res.returncode} in {time.time() - t0:.0f}s: {len(rows)} diagnostics, {symbols} symbols")
    return dict(rc=res.returncode, seconds=round(time.time() - t0), diagnostics=len(rows),
                mismatched_symbols=symbols, diagnostics_by_kind=dict(kinds.most_common()),
                binary=str(exe) if exe.exists() else None)


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=str(ROOT / "build/native-g2/link"))
    ap.add_argument("--manifest", default=str(ROOT / "config/link_manifest.tsv"))
    ap.add_argument("--elf", default=str(ROOT / "build/EBOOT.dec.BIN"))
    ap.add_argument("--imports", default=str(ROOT / "tools/native/imports.json"))
    ap.add_argument("--symbol-map", default=str(ROOT / "config/native_symbol_map.tsv"))
    ap.add_argument("--missing-targets", default=str(ROOT / "work/g2/missing/targets.tsv"),
                    help="tools/native/missing_functions.py output: with --trap-unresolved, every target that "
                         "needs a native entry gets a trap registered for its guest address")
    ap.add_argument("--recomp-obj", default="",
                    help="unit objects of tools/recomp/build_gt.sh (<build>/obj) for hybrid runs; default: "
                         "compile work/recomp/generated here (long)")
    ap.add_argument("--jobs", type=int, default=min(4, int(os.environ.get("JOBS", "4"))))
    ap.add_argument("--skip-compile", action="store_true", help="reuse the existing objects")
    ap.add_argument("--auto-var-init", choices=("zero", "pattern"), default=None,
                    help="compile rewrite objects with -ftrivial-auto-var-init=zero|pattern")
    ap.add_argument("--compile-only", action="store_true")
    ap.add_argument("--no-link", action="store_true")
    ap.add_argument("--seed", metavar="DIR", help="start an empty --out from this finished build (see seed())")
    ap.add_argument("--no-lto", action="store_true", help="skip the -flto type-mismatch link")
    ap.add_argument("--trap-unresolved", action="store_true",
                    help="link abort() stubs for unresolved call symbols (counts stay in the report)")
    ap.add_argument("--allow-multiple-definition", action="store_true",
                    help="link duplicate definitions first-wins (counts stay in the report)")
    args = ap.parse_args()
    args.jobs = max(1, min(os.cpu_count() or 4, args.jobs))
    out = Path(args.out).resolve()  # ninja runs with -C out; relative rule paths would nest under it
    for d in ("obj", "gen", "report"):
        (out / d).mkdir(parents=True, exist_ok=True)

    code_ranges, image = read_elf_layout(args.elf)
    imp_rows = json.loads(Path(args.imports).read_text())["imports"]
    imports = {int(r["stub_va"], 16): {"symbol": r["symbol"], "row": r} for r in imp_rows}
    manifest = read_manifest(args.manifest)
    units = []
    for addr, src in manifest:
        kind = "import" if addr in imports else "func"
        units.append({"addr": addr, "src": src, "obj": object_path(out, src), "kind": kind})
    compile_units = [u for u in units if u["kind"] == "func"]
    log(f"manifest: {len(units)} addresses, {len(compile_units)} to compile, "
        f"{len(units) - len(compile_units)} import stubs (shims)")

    if args.seed:
        seed(out, Path(args.seed).resolve())
    write_ninja(out, compile_units, args.auto_var_init)
    if not args.skip_compile:
        run_ninja(out, args.jobs)
    failed, warned = collect_compile_status(compile_units)
    commit = out / "COMMIT"
    commit.unlink(missing_ok=True)
    git = ["git", "-C", str(ROOT)]
    if not failed and not subprocess.run([*git, "status", "--porcelain", "-uno", "rewrite"], capture_output=True).stdout:
        commit.write_bytes(subprocess.run([*git, "rev-parse", "HEAD"], capture_output=True).stdout)
    with open(out / "report/compile_failures.tsv", "w") as f:
        f.write("status\taddr\tfile\tfirst diagnostic\n")
        for u, msg in failed:
            f.write(f"error\t0x{u['addr']:08x}\t{u['src']}\t{msg.strip()}\n")
        for u, msg in warned:
            f.write(f"warning\t0x{u['addr']:08x}\t{u['src']}\t{msg.strip()}\n")
    log(f"compile: {len(compile_units) - len(failed)} objects, {len(failed)} failed, "
        f"{len(warned)} with warnings (fail check.sh -Werror)")
    if args.compile_only:
        return
    import proto_gate

    objs = [str(u["obj"]) for u in compile_units if u["obj"].exists()]
    t0 = time.time()
    scan = nm_scan(objs, out / "scan", args.jobs)
    protos = proto_gate.load_aux(objs, scan, out / "scan", args.jobs)
    func_names = protos.function_names()
    log(f"scan: {len(scan)} objects, {len(func_names)} declared function names in {time.time() - t0:.0f}s")

    r = resolve(args, units, scan, code_ranges, image, imports, func_names, read_symbol_map(args.symbol_map))
    code_rows = classify_code_data(r["code_data"], r["referenced"], r["canon"], args.jobs)
    for name, addr, cat, _u, _o, _n in code_rows:
        if cat in ("a-function-address", "a+b-mixed"):
            r["provides"][name] = r["canon"][addr]
            r["resolved_kinds"]["data name on code address -> native function (address taken)"] += 1
        else:
            r["resolved_kinds"]["data name on code address -> guest address"] += 1
    with open(out / "report/code_data_uses.tsv", "w") as f:
        f.write("category\tsymbol\taddress\tresolved to\tuses (relocations)\taddends\treferencing objects\n")
        for name, addr, cat, u, offs, nobj in sorted(code_rows, key=lambda x: (x[2], x[1])):
            uses = ",".join(f"{k}={v}" for k, v in sorted(u.items()))
            f.write(f"{cat}\t{name}\t0x{addr:08x}\t{r['provides'][name]}\t{uses}\t"
                    f"{' '.join(hex(o) for o in offs)}\t{nobj}\n")
    unresolved_calls = sorted(name for kind, name, addr, refs in r["unresolved"]
                              if name in func_names)
    traps = {}  # code address without a native function -> trap symbol registered for its guest VA
    if args.trap_unresolved:
        for kind, name, addr, refs in sorted(r["unresolved"]):
            if name in func_names and addr is not None and kind.startswith("callee-address"):
                traps.setdefault(addr, name)
        # Function pointers to code with no native function (atexit destructors, callbacks): one trap
        # per address, so a native call through the pointer aborts with a name instead of jumping
        # into the arena, and the HLE sees the guest address.
        for name, addr, cat, *_ in code_rows:
            if cat == "a-address-of-non-entry":
                if addr not in traps:
                    traps[addr] = name
                    unresolved_calls.append(name)
                    r["provides"].pop(name, None)
                else:
                    r["provides"][name] = traps[addr]
        # Code-pointer words in EBOOT data (vtables, .ctors, callbacks) whose target has no rewrite: the
        # loader rewrites them to these traps instead of leaving guest addresses a native call would
        # jump to.
        mt = Path(args.missing_targets)
        if mt.exists():
            for line in mt.read_text().splitlines()[1:]:
                cols = line.split("\t")
                addr = int(cols[0], 16)
                if cols[2] == "yes" and addr not in traps and addr not in r["canon"] and addr not in imports:
                    traps[addr] = f"gt_native_missing_{addr:08x}"
                    unresolved_calls.append(traps[addr])
        unresolved_calls = sorted(set(unresolved_calls))
    write_aliases(out / "gen/gt_native_aliases.ld", r["provides"])
    sigs = proto_gate.signatures(protos, set(r["canon"].values()) | set(traps.values()), args.jobs)
    n_table = write_fn_table(out / "gen/gt_native_fn_table.S", r["canon"], imports, traps, sigs)
    subprocess.check_call(["gcc", "-c", str(out / "gen/gt_native_fn_table.S"), "-o", str(out / "gen/gt_native_fn_table.o")])
    # -fno-lto: the objects are fat LTO objects and gcc would otherwise LTO-link them (lto-wrapper reads
    # -flto from the objects); the regular link uses their machine code.
    rsp_items = ["-fno-lto", str(out / "gen/gt_native_fn_table.o"), str(out / "gen/gt_native_aliases.ld")] + objs
    if args.trap_unresolved:  # also without a single one: build_game.py compiles the file
        write_traps(out / "gen/gt_native_traps.c", unresolved_calls)
        subprocess.check_call(["gcc", "-c", "-fno-pie", "-O2", str(out / "gen/gt_native_traps.c"),
                               "-o", str(out / "gen/gt_native_traps.o")])
        rsp_items.append(str(out / "gen/gt_native_traps.o"))
    if args.allow_multiple_definition:
        rsp_items.insert(1, "-Wl,--allow-multiple-definition")
    (out / "gen/link.rsp").write_text("\n".join(shlex.quote(i) for i in rsp_items) + "\n")

    with open(out / "report/unresolved.tsv", "w") as f:
        f.write("kind\tsymbol\taddress\treferencing objects\n")
        for kind, name, addr, refs in sorted(r["unresolved"]):
            f.write(f"{kind}\t{name}\t{'' if addr is None else f'0x{addr:08x}'}\t{refs}\n")
    with open(out / "report/definitions.tsv", "w") as f:
        f.write("issue\tsymbol\tobjects\n")
        for n, objs_ in sorted(r["duplicates"].items()):
            f.write(f"duplicate-definition\t{n}\t{' '.join(objs_)}\n")
        for n in r["collisions"]:
            f.write(f"collides-with-host-library\t{n}\t{' '.join(r['duplicates'].get(n, []))}\n")
        for n in r["eboot_data_defs"]:
            f.write(f"object-defines-eboot-data-symbol\t{n}\t\n")
        for n, addr, obj in r["second_defs"]:
            f.write(f"second-function-for-address\t{n}\t{obj} (canonical 0x{addr:08x}: {r['canon'][addr]})\n")
        for n, why in r["comment_conflicts"]:
            f.write(f"header-address-ambiguous-for-reference\t{n}\t{why}\n")
        for issue, u, extra in r["canon_issues"]:
            f.write(f"canonical-{issue}\t0x{u['addr']:08x} {u['src']}\t{extra}\n")
    with open(out / "report/comment_aliases.tsv", "w") as f:
        f.write("symbol\theader address\tresolved to\n")
        for n, addr, tgt in sorted(r["comment_aliases"]):
            f.write(f"{n}\t0x{addr:08x}\t{tgt}\n")

    summary = {
        "manifest_addresses": len(units), "compiled": len(objs), "compile_failed": len(failed),
        "compile_warned": len(warned), "import_stub_addresses": len(units) - len(compile_units),
        "canonical_functions": len(r["canon"]), "fn_table_entries": n_table, "fn_table_trap_entries": len(traps),
        "provided_symbols": len(r["provides"]), "resolved_by_kind": dict(r["resolved_kinds"].most_common()),
        "unresolved_total": len(r["unresolved"]),
        "unresolved_by_kind": dict(Counter(k for k, *_ in r["unresolved"]).most_common()),
        "duplicate_definitions": len(r["duplicates"]), "host_library_collisions": len(r["collisions"]),
        "objects_defining_eboot_data": len(r["eboot_data_defs"]),
        "second_functions_for_an_address": len(r["second_defs"]),
        "code_address_data_names": dict(Counter(c for _n, _a, c, *_ in code_rows).most_common()),
        "missing_functions": write_missing_functions(
            out / "report/missing_functions.tsv",
            [(a, n, "call") for k, n, a, _r in r["unresolved"] if k.startswith("callee-address")] +
            [(a, n, "pointer") for n, a, c, *_ in code_rows if c == "a-address-of-non-entry"],
            ROOT / "work/recomp/logs/baseline_report_functions_auto.csv"),
        "canonical_symbol_issues": dict(Counter(i for i, *_ in r["canon_issues"])),
    }

    t0 = time.time()
    gate = proto_gate.run_gate(protos, r["provides"], r["canon"], {a: i["row"] for a, i in imports.items()},
                               scan, out / "report/prototype_mismatches.tsv", args.jobs)
    summary["prototype_gate"] = gate
    log(f"prototype gate: {gate['mismatching_bindings']} of {gate['checked_bindings']} bindings mismatch "
        f"({time.time() - t0:.0f}s)")

    if not args.no_link:
        rc, text, exe = cmake_link(args, out, out / "gen/link.rsp")
        (out / "report/link.log").write_text(text)
        und, mul = link_errors(text)
        summary["link"] = {"rc": rc, "undefined_symbols": len(und), "multiple_definitions": len(mul),
                           "binary": str(exe) if exe.exists() else None}
        with open(out / "report/link_undefined.tsv", "w") as f:
            f.write("symbol\treferences\n")
            for n, c in und.most_common():
                f.write(f"{n}\t{c}\n")
        log(f"link rc={rc}: {len(und)} undefined, {len(mul)} multiple definitions")
        if not args.no_lto:
            summary["lto_gate"] = lto_link(args, out, out / "gen/link.rsp")
    (out / "report/summary.json").write_text(json.dumps(summary, indent=1) + "\n")
    print(json.dumps(summary, indent=1))


if __name__ == "__main__":
    main()
