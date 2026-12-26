#!/usr/bin/env bash
# Headless run of the recompiled EBOOT. Usage: run_gt.sh [seconds]
set -euo pipefail
cd "$(dirname "$0")/../.."
SECS=${1:-15}
mkdir -p work/recomp/logs work/recomp/memstick/PSP/SAVEDATA
timeout "${TIMEOUT:-$((SECS + 10))}" work/recomp/build/gt_headless \
  --elf build/EBOOT.dec.BIN --game "ISO/Gran Turismo.iso" --max-seconds "$SECS" \
  --log work/recomp/logs/run.log --dump-dir work/recomp/logs
