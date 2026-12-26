#!/usr/bin/env bash
# Gate for changes to the r9 harness: unit tests, reference verdicts, negative controls, synth.
# Usage: tools/diff/tests/gate.sh   (seconds; run from any checkout)
set -euo pipefail
cd "$(dirname "$0")/../../.."
cargo test --release --quiet -p r9 --manifest-path rust/Cargo.toml
# The reference verdicts are recorded on the PPSSPP contexts.
bash tools/diff/batch.sh tools/diff/tests/reference.txt --ctx-dir work/diff/ctx_ppsspp --out reference >/dev/null
python3 - <<'PY'
import json, sys
want = json.load(open("tools/diff/tests/reference_expected.json"))
got = {r["name"]: r["status"] for r in map(json.loads, open("work/diff/results/reference.jsonl"))}
bad = [f"REFERENCE-DRIFT {n}: expected {w} got {got.get(n)}" for n, w in want.items() if got.get(n) != w]
print("\n".join(bad) or f"reference verdicts unchanged ({len(want)}/{len(want)})")
sys.exit(bool(bad))
PY
python3 tools/diff/tests/run_mutants.py
bash tools/diff/tests/test_synth_includes.sh
bash tools/diff/tests/test_synth_eabi.sh
python3 tools/diff/tests/test_r6_masks.py
