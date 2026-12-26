#!/usr/bin/env python3
"""Calls of the game's sprintf family whose format needs more words than the C call passes.

A dropped argument prints a stale register: 0x29a650 (long to text) lost its 64-bit value that way.
Prints: function, call, format, words needed, words passed. A 64-bit conversion (the game's printf reads %ld as 64 bits too) needs two words
(plus one when it would start on an odd argument register)."""
import re, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ELF = (ROOT / "build/EBOOT.dec.BIN").read_bytes()
PH = struct.unpack_from("<I", ELF, 28)[0]
SEGS = [struct.unpack_from("<8I", ELF, PH + 32 * i) for i in range(2)]
# address of the function: index of its format argument
FUNCS = {"00333640": 1, "0033367c": 2, "003775d8": 1, "00377660": 2}
CALL = re.compile(r"\b(\w*?_(?:%s))\s*\(" % "|".join(FUNCS))
CONV = re.compile(rb"%(?:%|[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?(hh|h|ll|l|L|q)?([diouxXcCsSpeEfgGn]))")


def cstring(addr):
    for _, off, va, _, size, *_ in SEGS:
        if va <= addr < va + size:
            start = off + addr - va
            return ELF[start:ELF.index(b"\0", start)]
    return None


def arguments(text, pos):
    depth, start, out = 1, pos, []
    quote = None
    i = pos
    while depth:
        c = text[i]
        if quote:
            if c == "\\":
                i += 1
            elif c == quote:
                quote = None
        elif c in "\"'":
            quote = c
        elif c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if not depth:
                out.append(text[start:i].strip())
        elif c == "," and depth == 1:
            out.append(text[start:i].strip())
            start = i + 1
        i += 1
    return out


def words(fmt, first):
    """Argument words from position `first` (register index 0 = a0) that `fmt` consumes."""
    at = first
    for m in CONV.finditer(fmt):
        if m.group(0) == b"%%":
            continue
        at += (m.group(1) == b"*") + (m.group(2) == b"*")
        wide = m.group(4) in b"eEfgG" or m.group(3) in (b"l", b"ll", b"q", b"L")
        if wide:
            at += at & 1
        at += 2 if wide else 1
    return at - first


def main():
    rows = [l.rstrip("\n").split("\t") for l in open(ROOT / "config/link_manifest.tsv") if l.startswith("0x")]
    calls = bad = unknown = 0
    for addr, path, *_ in rows:
        text = (ROOT / path).read_text(errors="replace")
        if not CALL.search(text):
            continue
        body = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m.group(0)), text, flags=re.S)
        for m in CALL.finditer(body):
            line = body[body.rfind("\n", 0, m.start()) + 1:m.start()]
            if re.match(r"\s*(extern|static|typedef|u32|s32|void)\b", line):
                continue
            index = FUNCS[m.group(1)[-8:]]
            args = arguments(body, m.end())
            if len(args) <= index:
                continue
            calls += 1
            ref = re.search(r"([0-9a-f]{8})\b", args[index])
            literal = re.fullmatch(r'"((?:[^"\\]|\\.)*)"', args[index])
            fmt = literal.group(1).encode() if literal else cstring(int(ref.group(1), 16)) if ref else None
            if fmt is None:
                unknown += 1
                print(f"{addr}\t{m.group(1)}\tUNKNOWN FORMAT {args[index][:60]}\t-\t{len(args) - index - 1}\t{path}")
                continue
            need, have = words(fmt, index + 1), len(args) - index - 1
            if m.group(1)[-8:] in ("003775d8", "00377660"):  # pointers only
                need = sum(1 for c in CONV.finditer(fmt) if c.group(0) != b"%%") if b"%*" not in fmt else have
            if have < need:
                bad += 1
                print(f"{addr}\t{m.group(1)}\t{fmt!r}\t{need}\t{have}\t{path}")
    print(f"calls {calls}, too few arguments {bad}, format not constant {unknown}", file=sys.stderr)


main()
