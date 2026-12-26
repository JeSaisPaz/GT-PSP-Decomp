#!/usr/bin/env bash
# gt_native behind gt_headless's command line, for tools/diff/scenarios/run.py --exe. GT_NATIVE and
# GT_RECOMP_LIST as in play.sh; GT_WAIT_EDGES=N: --wait-edges N (use 65536 on both sides of a native against recompiled comparison).
set -euo pipefail
args=()
while [ $# -gt 0 ]; do
  case $1 in
    --save-dir) args+=(--save-dir "$2"); shift 2 ;;
    --dump-dir|--ge-threads) shift 2 ;;
    --keep-running) shift ;;
    *) args+=("$1"); shift ;;
  esac
done
[ -n "${GT_RECOMP_LIST:-}" ] && args+=(--recomp-list "$GT_RECOMP_LIST")
[ -n "${GT_WAIT_EDGES:-}" ] && args+=(--wait-edges "$GT_WAIT_EDGES")
exec "${GT_NATIVE:-build/native-g2/link/cmake/gt_native}" --ram 32M "${args[@]}"
