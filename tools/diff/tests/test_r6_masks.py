#!/usr/bin/env python3
"""Regression test for the r6 least-fixed-point argument masks."""
import importlib.util
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools/diff"))
spec = importlib.util.spec_from_file_location("build_argmask", ROOT / "tools/diff/build_argmask.py")
ba = importlib.util.module_from_spec(spec)
spec.loader.exec_module(ba)

CHAIN = [0x35ab98, 0x35a9f8, 0x47064c, 0x470458]
EXPECTED = {0x35ab98: 0x0003, 0x35a9f8: 0x0003, 0x47064c: 0x0003, 0x470458: 0x0007}
# Dead native-frame saves (0x37348c a2/a3/t0-t3 spills) must not make stale
# caller-saved registers live in its callers (Range8y 0x00476470 case).
EXTRA = {0x37348c: 0x0003, 0x35d5e0: 0x0007, 0x47435c: 0x0007}


def main():
    a = ba.Analyzer()
    forward = {addr: a._pair(addr)[0] for addr in CHAIN}
    reverse = {addr: a._pair(addr)[0] for addr in reversed(CHAIN)}
    assert forward == reverse, (forward, reverse)
    assert forward == EXPECTED, (forward, EXPECTED)
    assert {addr: a._pair(addr)[0] for addr in EXTRA} == EXTRA, {
        addr: hex(a._pair(addr)[0]) for addr in EXTRA}

    b = ba.Analyzer()
    reverse_fresh = {addr: b._pair(addr)[0] for addr in reversed(CHAIN)}
    assert reverse_fresh == forward, (reverse_fresh, forward)

    listed = {}
    for line in (ROOT / "work/diff/argmask.txt").read_text().splitlines():
        parts = line.split()
        if len(parts) >= 2:
            listed[int(parts[0], 16)] = int(parts[1], 16)
    for addr, mask in {**EXPECTED, **EXTRA}.items():
        runtime_addr = ba.LOAD + addr
        assert listed.get(runtime_addr) == mask, (hex(runtime_addr), hex(listed.get(runtime_addr, -1)), hex(mask))
    print("r6 least-fixed-point arg masks: PASS")


if __name__ == "__main__":
    main()
