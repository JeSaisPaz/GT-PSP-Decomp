#!/usr/bin/env bash
# Regression test: synthetic argument seeding follows PSP EABI separate GPR/FPR
# sequences, a0-a3/t0-t3 GPR slots, and 64-bit GPR pair alignment.
set -euo pipefail
cd "$(dirname "$0")/../../.."
python3 - <<'PY'
import sys
sys.path.insert(0, "tools/diff")
import synth

def proto(*items):
    out = []
    for i, (base, ptr, arr) in enumerate(items):
        out.append({"name": f"a{i}", "base": base, "ptr": ptr, "array": arr})
    return out

# Mixed pointer, float, u64: pointer goes a0; float goes f12; u64 aligns past
# the odd GPR slot (a1 padding) and lands in a2/a3 (gpr 6/7).
b = synth.SynthBuilder("", {}, {}, b"\0" * synth.RAM_SIZE, 1, {})
stack = []
gpr, fpr = b.setup_args(proto(("u32", 1, False), ("float", 0, False), ("u64", 0, False)), stack)
assert gpr[4] != 0, gpr
assert gpr[5] == 0, ("64-bit pair must pad a1", gpr)
assert 4 not in fpr and 5 not in fpr, fpr
assert 12 in fpr, ("float must seed f12", fpr)

# Independent sequences: float then pointer and pointer then float use same ABI.
b2 = synth.SynthBuilder("", {}, {}, b"\0" * synth.RAM_SIZE, 1, {})
g1, f1 = b2.setup_args(proto(("float", 0, False), ("u32", 1, False)), [])
g2, f2 = b2.setup_args(proto(("u32", 1, False), ("float", 0, False)), [])
assert g1[4] != 0 and g2[4] != 0, (g1, g2)
assert 12 in f1 and 12 in f2, (f1, f2)
assert 4 not in f1 and 5 not in f1 and 5 not in g1, (g1, f1)

# Fifth integer arg goes to t0 (gpr 8), and the ninth spills to stack.
b3 = synth.SynthBuilder("", {}, {}, b"\0" * synth.RAM_SIZE, 2, {})
s3 = []
g3, _ = b3.setup_args(proto(*[("u32", 0, False)] * 9), s3)
for r in range(4, 12):
    assert r in g3, g3
assert len(s3) == 1, s3
print("synth EABI arg layout OK")
PY
echo "test_synth_eabi.sh: PASS"
