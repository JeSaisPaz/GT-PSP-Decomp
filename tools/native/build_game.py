#!/usr/bin/env python3
"""Builds the game image (runtime/native/gt_game_image.h) with the bundled Zig: every canonical file of
config/link_manifest.tsv plus the generated link inputs -> one static ELF file that gt_native --code runs on
Linux and Windows.

  build_game.py --zig DIR/zig --gen build/native-g2/link/gen --shims <dir of gt_native_shims.c> --out DIR
  build_game.py --zig DIR/zig --compile-only --out DIR      only the rewritten C, unoptimised, no link (CI;
                                                             needs nothing from the disc)

--gen: gt_native_aliases.ld, gt_native_fn_table.S and gt_native_traps.c of tools/native/build_link.py
(--trap-unresolved). Objects are reused while they are newer than their sources.
Files of one folder share a header and are compiled --group at a time as one unit, which takes an eighth of the
time; a unit that does not compile (two files declare something differently) is split in halves.
shortcut: a changed header recompiles nothing; delete DIR/obj after one.
"""
import argparse
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
IMAGE_BASE = 0x60000000  # GT_GAME_IMAGE_BASE
# Non-PIC code for addresses below 2 GiB; no red zone, because Windows writes below the stack pointer when it
# reports an exception; no unwind tables, nothing reads them.
CFLAGS = ("--target=x86_64-linux-gnu -std=gnu89 -O2 -g0 -w -fno-pic -fno-pie -mno-red-zone -fno-strict-aliasing "
          "-fwrapv -fno-delete-null-pointer-checks -fno-asynchronous-unwind-tables -fno-stack-protector -nostdinc").split()
LIBC = ("include", "libc/include/x86-linux-gnu", "libc/include/generic-glibc", "libc/include/x86-linux-any",
        "libc/include/any-linux-any")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--zig", required=True, type=Path)
    ap.add_argument("--gen", type=Path)
    ap.add_argument("--shims", type=Path)
    ap.add_argument("--compile-only", action="store_true")
    ap.add_argument("--out", required=True, type=Path)
    ap.add_argument("--manifest", default=ROOT / "config/link_manifest.tsv")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--group", type=int, default=32,
                    help="files per unit; 1 for hybrid runs, where a call inside a unit could miss a patched entry")
    args = ap.parse_args()
    if not args.compile_only and not (args.gen and args.shims):
        ap.error("--gen and --shims are required unless --compile-only")
    zig, out = args.zig.resolve(), args.out.resolve()
    cc = [str(zig), "clang", *CFLAGS, f"-I{ROOT / 'rewrite/include'}"]
    for d in LIBC:
        cc += ["-isystem", str(zig.parent / "lib" / d)]
    native = f"-I{ROOT / 'runtime/native'}"
    # (sources, object without .o, extra flags). The import stubs' files are replaced by the generated shims.
    if args.compile_only:
        cc.append("-O0")
        units = []
    else:
        gen, shims = args.gen.resolve(), args.shims.resolve()
        units = [([gen / "gt_native_fn_table.S"], "gen/fn_table", []), ([gen / "gt_native_traps.c"], "gen/traps", []),
                 ([shims / "gt_native_shims.c"], "gen/shims", [native]),
                 ([ROOT / "runtime/native/game_image_glue.c"], "gen/glue", [native, "-std=gnu11", "-ffreestanding", "-fno-builtin"])]
    stubs = {int(i["stub_va"], 16) for i in json.loads((ROOT / "tools/native/imports.json").read_text())["imports"]}
    folders = {}
    for line in Path(args.manifest).read_text().splitlines():
        if line and not line.startswith("#"):
            addr, src = line.split("\t")[:2]
            if int(addr, 16) not in stubs:
                folders.setdefault(os.path.dirname(src), {})[src] = None
    for folder, files in folders.items():
        files = sorted(files)
        for i in range(0, len(files), args.group):
            units.append(([ROOT / f for f in files[i:i + args.group]], f"obj/{folder.removeprefix('rewrite/')}/{i // args.group}", []))

    # A changed header may be in any object: all are made again (25 s). So may a .c file that is no unit's own
    # (game_image_glue.c includes race_hooks.c).
    compiled = {s for sources, _, _ in units for s in sources}
    headers = max(h.stat().st_mtime for folder in ("rewrite", "runtime/native") for kind in ("*.h", "*.inc", "*.c")
                  for h in (ROOT / folder).rglob(kind) if kind != "*.c" or (folder == "runtime/native" and h not in compiled))

    def compile_unit(sources, name, flags):
        """-> [object files], [(source, error)]"""
        obj, unit = out / f"{name}.o", sources[0]
        obj.parent.mkdir(parents=True, exist_ok=True)
        newest = max(headers, *(s.stat().st_mtime for s in sources))
        if len(sources) > 1:
            unit = out / f"{name}.c"
            text = "".join(f'#include "{s.as_posix()}"\n' for s in sources)
            if not unit.exists() or unit.read_text() != text:
                unit.write_text(text)
                newest = float("inf")
        if obj.exists() and obj.stat().st_mtime > newest:
            return [obj], []
        # A killed compiler must not leave a file the next run takes for a finished object.
        p = subprocess.run([*cc, *flags, "-c", str(unit), "-o", f"{obj}.tmp"], capture_output=True, text=True)
        if p.returncode == 0:
            os.replace(f"{obj}.tmp", obj)
            return [obj], []
        if len(sources) == 1:
            return [], [(unit, p.stderr)]
        half = len(sources) // 2
        a, b = (compile_unit(part, f"{name}{side}", flags) for part, side in ((sources[:half], "a"), (sources[half:], "b")))
        return a[0] + b[0], a[1] + b[1]

    t0 = time.time()
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(lambda u: compile_unit(*u), units))
    objects = [o for objs, _ in results for o in objs]
    failed = [f for _, errors in results for f in errors]
    print(f"compiled {sum(len(u[0]) for u in units) - len(failed)} files into {len(objects)} objects in {time.time() - t0:.0f} s")
    for src, err in failed[:10]:
        print(src, err[:300])
    if failed:
        return 1
    if args.compile_only:
        return 0

    t0 = time.time()
    rsp = out / "link.rsp"
    rsp.write_text("\n".join(f'"{o.as_posix()}"' for o in objects) + "\n")
    aliases = gen / "gt_native_aliases.ld"

    def link():
        return subprocess.run([str(zig), "ld.lld", "-static", "-no-pie", f"--image-base={IMAGE_BASE:#x}", "-e", "gt_game_image",
                               "--allow-multiple-definition", "--wrap=fn_str_existpatch_002230ac",
                               "-z", "max-page-size=0x10000", "-z", "separate-loadable-segments",
                               "--strip-debug", "--error-limit=0", str(aliases), f"@{rsp}", "-o", str(out / "gt_game.bin")],
                              capture_output=True, text=True)

    p = link()
    # build_link.py aliases the names gcc's objects refer to; gcc drops some calls Zig keeps. Developers only: the
    # completed alias file is what ships.
    table = dict(re.findall(r"\.long 0x([0-9a-f]{8}), 0\n\t\.quad (\w+)", (gen / "gt_native_fn_table.S").read_text()))
    extra = {}
    for name in re.findall(r"undefined symbol: (\w+)", p.stderr):
        if re.search(r"_[0-9a-f]{8}$", name):  # a function's, or the guest address of EBOOT data
            guest = 0x08804000 + int(name[-8:], 16)
            extra[name] = table.get(f"{guest:08x}", f"{guest:#010x}")
    if extra:
        with open(aliases, "a") as f:
            f.writelines(f"PROVIDE({n} = {t});\n" for n, t in sorted(extra.items()))
        print(f"added {len(extra)} aliases only Zig's objects need: {' '.join(sorted(extra))}")
        p = link()
    (out / "link.log").write_text(p.stderr)
    size = (out / "gt_game.bin").stat().st_size if p.returncode == 0 else 0
    print(f"link rc={p.returncode} in {time.time() - t0:.1f} s, gt_game.bin {size / 1e6:.1f} MB")
    print("\n".join(p.stderr.splitlines()[:8]))
    return p.returncode


if __name__ == "__main__":
    sys.exit(main())
