#!/usr/bin/env bash
# Plays the native x64 build in a window. Keyboard: arrows, Z cross, X circle, A square, S triangle,
# Q/E shoulders, P start (Enter is cross, Escape circle), Backspace select, F11 full screen
# (controls.ini changes them).
#
# usage: tools/native/play.sh [--exact] [gt_native args...]
#   Draws on the graphics card at 1920x1088 (--scale N: N times 480x272), with pictures between the game's 60
#   a second when the display shows more (--fps 60: none). --exact draws on the processor,
#   pixel for pixel as the PSP, and is also what a PC without a usable graphics driver gets.
#   The functions in config/native_functions.txt run natively, every other one recompiled. The memory
#   stick (saves) is build/native-g2/memstick, first filled from memstick-day331 beside it; --ms0 DIR
#   takes another one. The porting work's jobs stand still while the window is open (quiet.py).
#   GT_NATIVE       another binary (default: build/native-g2/link/cmake/gt_native)
#   GT_RECOMP_LIST  another selection (gt_native --recomp-list)
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/../.." && pwd)
cd "$ROOT"
bin=${GT_NATIVE:-build/native-g2/link/cmake/gt_native}
[ -x "$bin" ] || { echo "play.sh: no $bin; build it with tools/native/build_link.py" >&2; exit 2; }
list=${GT_RECOMP_LIST:-build/native-g2/recomp.list}
[ -n "${GT_RECOMP_LIST:-}" ] || { echo all; sed -n 's/^0x/!0x/p' config/native_functions.txt; } > "$list"
saves=build/native-g2/memstick
if [ ! -d "$saves/PSP/SAVEDATA" ] && [ -d "$saves-day331" ]; then mkdir -p "$saves" && cp -r "$saves-day331/." "$saves/"; fi

log=build/native-g2/logs/play.log
mkdir -p "${log%/*}"

exact=
[ "${1:-}" != --exact ] || { exact=1; shift; }
game= quiet=
# The jobs first: they must go on even if the game hangs.
trap 'set +e; [ -z "$quiet" ] || { kill "$quiet"; wait "$quiet"; } 2>/dev/null; [ -z "$game" ] || kill -KILL "$game" 2>/dev/null' EXIT
trap 'exit 130' INT TERM HUP

# play DRIVER [gt_native args...]: the game on a Vulkan driver (vulkan_env.sh) unless the caller chose one
play() {
  local on=(tools/ge/vulkan_env.sh "$1") status=0
  shift
  [ -z "${VK_ICD_FILENAMES:-}${VK_DRIVER_FILES:-}" ] || on=()
  rm -f "$log"
  "${on[@]}" "$bin" --window --ram 32M --ms0 "$saves" --log "$log" --recomp-list "$list" "$@" &
  game=$!
  if [ -e tools/native/quiet.py ]; then python3 tools/native/quiet.py "$game" & quiet=$!; fi
  wait "$game" || status=$?
  game=
  [ -z "$quiet" ] || wait "$quiet" || true
  quiet=
  return "$status"
}

if [ -z "$exact" ]; then
  status=0
  play dzn --ge-backend gpu --scale 4 --anisotropy 16 --fps 144 "$@" || status=$?
  if [ "$status" = 0 ] || grep -qs 'drawing on' "$log"; then exit "$status"; fi
  echo "play.sh: the graphics card cannot be used ($(sed -n 's/.*\[error\] //p' "$log" 2>/dev/null)); drawing on the processor" >&2
fi
play lavapipe "$@"
