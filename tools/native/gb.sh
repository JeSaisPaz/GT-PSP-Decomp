#!/bin/bash
# gb.sh STOP_US RANGES...: native-against-recompiled bisection of a race fault with a measured value (spd.py).
# Each RANGES is one run of race_suzuka_east_native, all native except these functions recompiled: comma-separated
# lines for gt_native --recomp-list ("0xe8000-0x120000", "0x63de8,!0x63df0", "all", "none"). At most JOBS (4) at a time.
#   env GT=path of gt_native, OUT=directory for the runs, JOBS, HUD=address for spd.py
# A range that contains the fault gives the values of the "all" run.
cd "$(dirname "$0")/../.." || exit 1
gt=${GT:-work/lanes/native/link/cmake/gt_native}; out=${OUT:-work/lanes/native/bisect}; stop=$1; shift
[ $# -gt 0 ] || { sed -n '2,7p' "$0"; exit 2; }
run() {
  local dir; dir=$PWD/$out/$stop.$(printf %s "$1" | tr -c 'A-Za-z0-9-' _ | cut -c1-60).$(printf %s "$1" | cksum | cut -d' ' -f1)
  rm -rf "$dir"; mkdir -p "$dir"; cp -r work/diff/scenario_saves/day331 "$dir/ms0"
  printf %s "$1" | sed 's/^none$/!all/' | tr , '\n' > "$dir/list"; echo >> "$dir/list"
  nice -n 19 "$gt" --ram 32M --elf build/EBOOT.dec.BIN --game "ISO/Gran Turismo.iso" --no-pace --stop-at-us "$stop" \
    --max-seconds 1500 --ms0 "$dir/ms0" --log "$dir/log" --input-script tools/diff/scenarios/race_suzuka_east_native.txt \
    --dump-ram "$dir/ram.bin" --recomp-list "$dir/list" > "$dir/out" 2>&1
  echo "$1: $(python3 tools/native/spd.py ${HUD:+--hud "$HUD"} "$dir/ram.bin" | sed "s#^[^ ]* ##") | $(tail -1 "$dir/out" | cut -c1-90)"
}
for r in "$@"; do
  while [ "$(jobs -rp | wc -l)" -ge "${JOBS:-4}" ]; do wait -n; done
  run "$r" &
done
wait
