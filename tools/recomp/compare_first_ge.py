#!/usr/bin/env python3
"""Compare our dumped first GE list with the PPSSPP capture."""
import hashlib, json, sys
from pathlib import Path
root = Path(__file__).resolve().parents[2]
ours = root / "work/recomp/logs/first_ge.bin"
ref = root / "work/ppsspp/capture_first_ge/ge_displaylist.bin"
if not ours.exists():
    print("missing", ours); sys.exit(2)
a = ours.read_bytes(); b = ref.read_bytes()
print("ours", len(a), hashlib.sha256(a).hexdigest())
print("ref ", len(b), hashlib.sha256(b).hexdigest())
n = min(len(a), len(b))
print("prefix equal:", a[:n] == b[:n], "full equal:", a == b)
if a[:n] != b[:n]:
    for i, (x, y) in enumerate(zip(a, b)):
        if x != y:
            print(f"first diff at byte {i}: ours={x:02x} ref={y:02x} (word {i//4})")
            break
