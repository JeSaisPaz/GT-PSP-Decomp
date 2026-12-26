#!/usr/bin/env bash
# Native vs recompiled HLE trace differential.
#
# Runs the recompiled gt_headless and gt_native on one EBOOT, disc, --ram, input script and virtual stop
# time, then tools/trace/diff_trace.py on the two traces (recompiled = ref, native = got). State hashes:
# ram_hash_nostack (every guest thread stack masked: MIPS frames in the recompiled build, host fibers
# natively) when both traces carry it, else ram_hash (stacks unmasked: a recompiled binary built before
# the field) and data_hash. Each run gets its own working directory, so gt_headless's relative
# work/recomp/{logs,memstick} land under --out, never in the shared tree.
#
# usage: tools/native/trace_diff.sh [--ram 32M] [--stop-at-us N | --align-to-native] [--max-seconds S]
#            [--input-script FILE] [--out DIR] [--headless BIN] [--native BIN] [--elf FILE] [--game ISO]
#            [--recomp-list FILE] [-- diff_trace.py args]
#   --recomp-list      functions gt_native runs recompiled (hybrid build; gt_native --help)
#   --align-to-native  run gt_native first and record only as many calls from gt_headless as the native
#                      trace holds (for native runs that end early, e.g. at a link trap)
# Exit: diff_trace.py's (0 match, 1 divergence, 2 usage), 3 when a run writes no trace.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
RAM=32M STOP=0 ALIGN=0 MAXS=120 SCRIPT= LIST=
OUT=$ROOT/build/native-g2/trace_diff
HEADLESS=$ROOT/work/recomp/build/gt_headless
NATIVE=$ROOT/build/native-g2/link/cmake/gt_native
ELF=$ROOT/build/EBOOT.dec.BIN
GAME="$ROOT/ISO/Gran Turismo.iso"
DIFF_ARGS=()
while [ $# -gt 0 ]; do
  case "$1" in
    --ram) RAM=$2; shift 2 ;;
    --stop-at-us) STOP=$2; shift 2 ;;
    --align-to-native) ALIGN=1; shift ;;
    --max-seconds) MAXS=$2; shift 2 ;;
    --input-script) SCRIPT=$(realpath "$2"); shift 2 ;;
    --recomp-list) LIST=$(realpath "$2"); shift 2 ;;
    --out) OUT=$(realpath -m "$2"); shift 2 ;;
    --headless) HEADLESS=$(realpath "$2"); shift 2 ;;
    --native) NATIVE=$(realpath "$2"); shift 2 ;;
    --elf) ELF=$(realpath "$2"); shift 2 ;;
    --game) GAME=$(realpath "$2"); shift 2 ;;
    --) shift; DIFF_ARGS=("$@"); break ;;
    -h|--help) sed -n '2,20p' "$0"; exit 0 ;;
    *) echo "trace_diff.sh: unknown argument $1" >&2; exit 2 ;;
  esac
done
case "$RAM" in 32M|64M) ;; *) echo "trace_diff.sh: --ram must be 32M or 64M (the HLE window both builds share)" >&2; exit 2 ;; esac
for bin in "$HEADLESS" "$NATIVE"; do [ -x "$bin" ] || { echo "trace_diff.sh: missing $bin" >&2; exit 2; }; done

# The runtime reads its GE tables and fonts relative to the working directory.
for run in recomp native; do
  mkdir -p "$OUT/$run/work/recomp/logs"
  for name in work/hw work/psp-fonts build; do ln -sfn "$ROOT/$name" "$OUT/$run/$name"; done
done
rm -f "$OUT"/recomp.* "$OUT"/native.*
common=(--elf "$ELF" --game "$GAME" --no-pace --max-seconds "$MAXS")
[ -n "$SCRIPT" ] && common+=(--input-script "$SCRIPT")

run_native() {
  local stop=()
  [ "$STOP" != 0 ] && stop=(--stop-at-us "$STOP")
  [ -n "$LIST" ] && stop+=(--recomp-list "$LIST")
  (cd "$OUT/native" && "$ROOT/tools/heavy.sh" "$NATIVE" --ram "$RAM" "${common[@]}" "${stop[@]}" \
      --ms0 "$OUT/native/ms0" --trace "$OUT/native.jsonl" --log "$OUT/native.log" >"$OUT/native.out" 2>&1) || true
}
run_headless() {
  local stop=() ram=()
  [ "$STOP" != 0 ] && stop=(--stop-at-us "$STOP")
  [ -n "${MAX_CALLS:-}" ] && stop+=(--trace-max-calls "$MAX_CALLS")
  # 32M is gt_headless's built-in size; a binary built before --ram existed accepts only that.
  [ "$RAM" != 32M ] && ram=(--ram "$RAM")
  (cd "$OUT/recomp" && "$ROOT/tools/heavy.sh" "$HEADLESS" --keep-running "${ram[@]}" "${common[@]}" "${stop[@]}" \
      --trace "$OUT/recomp.jsonl" --log "$OUT/recomp.log" >"$OUT/recomp.out" 2>&1) || true
}

if [ "$ALIGN" = 1 ]; then
  run_native
  [ -s "$OUT/native.jsonl" ] || { echo "trace_diff.sh: gt_native wrote no trace (see $OUT/native.out)" >&2; exit 3; }
  read -r MAX_CALLS END_US < <(python3 -c '
import json, sys
recs = [json.loads(l) for l in open(sys.argv[1]) if l.strip()]
calls = [r for r in recs if r.get("type") == "call"]
print(len(calls), max([r.get("t_us", 0) for r in calls] + [0]))' "$OUT/native.jsonl")
  echo "trace_diff.sh: native run ended after ${MAX_CALLS} calls (${END_US} us); recording as many from gt_headless"
  run_headless
else
  run_headless
  run_native
fi
for t in recomp native; do
  [ -s "$OUT/$t.jsonl" ] || { echo "trace_diff.sh: $t run wrote no trace (see $OUT/$t.out)" >&2; exit 3; }
done

python3 - "$ROOT/tools/trace/masks.json" "$OUT" <<'PY'
import json, sys
from pathlib import Path
cfg = json.loads(Path(sys.argv[1]).read_text())
out = Path(sys.argv[2])
def has(name):
    for line in (out / f"{name}.jsonl").read_text().splitlines():
        rec = json.loads(line) if line.strip() else {}
        if rec.get("type") == "state" and "ram_hash_nostack" in rec.get("hashes", {}):
            return True
    return False
masked = has("recomp") and has("native")
cfg["state_hashes"] = ["ram_hash_nostack" if masked else "ram_hash", "data_hash"]
(out / "masks.json").write_text(json.dumps(cfg, indent=1) + "\n")
print("trace_diff.sh: state hashes " + ", ".join(cfg["state_hashes"]) +
      ("" if masked else " (thread stacks unmasked: a trace has no ram_hash_nostack)"))
PY
for t in recomp native; do
  echo "trace_diff.sh: $t: $(grep -m1 -E 'stop|stopped' "$OUT/$t.log" 2>/dev/null || tail -n1 "$OUT/$t.out")"
done
exec python3 "$ROOT/tools/trace/diff_trace.py" "$OUT/recomp.jsonl" "$OUT/native.jsonl" --config "$OUT/masks.json" "${DIFF_ARGS[@]}"
