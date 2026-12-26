#!/usr/bin/env python3
"""Build work/vol/inventory.tsv (path, size, magic-based type) and print summaries.

Usage: tools/vol/inventory.py [EXTRACTED_DIR] [OUT_TSV]
"""
import collections
import os
import sys


def classify(path, b, ext):
    if b.startswith(b"3SXT"):
        return "TXS3 texture"
    if b.startswith(b"3LDM"):
        return "3LDM model"
    if b.startswith(b"3bpg"):
        return "3bpg UI container"
    if b.startswith(b"CAR4"):
        return "CAR4 car data"
    if b.startswith(b"RIFF") and b[8:12] == b"WAVE":
        return "RIFF/WAVE audio"
    if b.startswith(b"ESGX"):
        return "ESGX sound"
    if b.startswith(b"SGXD"):
        return "SGXD sound bank"
    if b.startswith(b"BGML"):
        return "BGML BGM library"
    if b.startswith(b"ADCH012\x00"):
        return "ADCH012 Adhoc v12 .adc"
    if b.startswith(b"ADCH"):
        return "ADCH other .adc"
    if b.startswith(b"GTDB"):
        return "GTDB SpecDB table"
    if b.startswith(b"GTID"):
        return "GTID SpecDB index"
    if b.startswith(b"GTST"):
        return "GTST SpecDB string table"
    if b.startswith(b"GTCM"):
        return "GTCM course bin"
    if b.startswith(b"RT03"):
        return "RT03 rtext"
    if b.startswith(b"Gcif"):
        return "Gcif course info"
    if b.startswith(b"GCam"):
        return "GCam course camera"
    if b.startswith(b"SDEF"):
        return "SDEF course envptr"
    if b.startswith(b"MPNT"):
        return "MPNT"
    if b.startswith(b"PACL"):
        return "PACL course pack"
    if b.startswith(b"GADL"):
        return "GADL layout"
    if b.startswith(b"PSMF"):
        return "PSMF movie"
    if b.startswith(b"<?xml") or b.startswith(b"<GamePla"):
        return "XML text"
    if b.startswith(b"\x89PNG\r\n\x1a\n"):
        return "PNG image"
    if b.startswith(b"LGO\x00"):
        return "LGO logo font"
    if b.startswith(b"Project"):
        return "mproject UI text"
    if b.startswith(b"MComposi"):
        return "mwidget UI text"
    if ext == ".ad" and b"ADLN" in b[:160]:
        return "ADLN course .ad"
    if ext == ".dat":
        return "opaque .dat"
    if ext:
        return f"other {ext} (magic {b[:4].hex()})"
    return f"opaque (magic {b[:8].hex()})"


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else "extracted/vol"
    out_tsv = sys.argv[2] if len(sys.argv) > 2 else "work/vol/inventory.tsv"
    os.makedirs(os.path.dirname(os.path.abspath(out_tsv)) or ".", exist_ok=True)
    by_top = collections.defaultdict(lambda: [0, 0])
    by_type = collections.defaultdict(lambda: [0, 0])
    rows = []
    for dp, dn, fn in os.walk(root):
        dn.sort()
        for f in sorted(fn):
            p = os.path.join(dp, f)
            rel = os.path.relpath(p, root).replace(os.sep, "/")
            size = os.path.getsize(p)
            with open(p, "rb") as g:
                b = g.read(160)
            ext = os.path.splitext(f)[1].lower()
            typ = classify(rel, b, ext)
            rows.append((rel, size, typ))
            top = rel.split("/")[0] if "/" in rel else "(root)"
            by_top[top][0] += 1
            by_top[top][1] += size
            by_type[typ][0] += 1
            by_type[typ][1] += size
    rows.sort()
    with open(out_tsv, "w", encoding="utf-8") as out:
        out.write("path\tsize\ttype\n")
        for rel, size, typ in rows:
            out.write(f"{rel}\t{size}\t{typ}\n")
    print(f"files: {len(rows)}  bytes: {sum(r[1] for r in rows)}")
    print("\nBy top-level folder:")
    for top, (n, sz) in sorted(by_top.items(), key=lambda kv: -kv[1][1]):
        print(f"  {top:14} {n:6} {sz:12}  {sz / 1048576:8.2f} MiB")
    print("\nBy magic/type:")
    for typ, (n, sz) in sorted(by_type.items(), key=lambda kv: -kv[1][0]):
        print(f"  {typ:32} {n:6} {sz:12}  {sz / 1048576:8.2f} MiB")


if __name__ == "__main__":
    main()
