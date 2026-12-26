#!/usr/bin/env bash
# Run a heavy command (build, diff batch, PPSSPP capture, long test) under a shared
# machine-wide limit so many agents cannot overload the VM: at most $GT_HEAVY_SLOTS
# heavy jobs run at once (default 8), each at low CPU/IO priority. Others wait.
# Usage: tools/heavy.sh <command> [args...]   (use JOBS<=4 / -j4 inside)
set -euo pipefail
# Called from inside a heavy job (build_link.py does): that job already holds a slot, waiting for another could block all.
if [ -n "${GT_HEAVY_JOB:-}" ]; then exec "$@"; fi
# Every heavy job runs in the memory-limited gtpc.slice when that is set up, so it can die but not take the VM down.
if [ -f "$HOME/.config/systemd/user/gtpc.slice" ] && ! grep -q gtpc.slice /proc/self/cgroup; then
  exec systemd-run --user --scope --quiet --collect --slice=gtpc.slice -p OOMPolicy=continue -p MemoryMax=8G -p MemorySwapMax=1G -- "$0" "$@"
fi
slots=${GT_HEAVY_SLOTS:-8}
dir=${GT_HEAVY_DIR:-/tmp/gt-heavy-slots}
mkdir -p "$dir"
while :; do
  for i in $(seq 1 "$slots"); do
    exec {fd}>"$dir/slot$i"
    if flock -n "$fd"; then
      export JOBS=${JOBS:-4} CMAKE_BUILD_PARALLEL_LEVEL=${CMAKE_BUILD_PARALLEL_LEVEL:-4}
      GT_HEAVY_JOB=1 nice -n 10 ionice -c3 "$@"
      exit $?
    fi
    exec {fd}>&-
  done
  sleep 5
done
