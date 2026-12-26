#!/usr/bin/env bash
# r9 differential check of rewrites: builds rust/r9 when needed (cargo), then runs it.
# Usage: tools/diff/batch.sh <list-file|subsystem|file.c|0xADDR> [--contexts N] [--fuzz M]
#        [--jobs J] [--ctx-dir DIR] [--out NAME]     (gt-r9 without arguments explains them)
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
cargo build --release --quiet -p r9 --manifest-path "$root/rust/Cargo.toml"
bin="${CARGO_TARGET_DIR:-$root/rust/target}/release/gt-r9"
# Comparison tables derived from the EBOOT, PSPSDK headers and rewrite headers.
tables="$root/work/diff"
[ -f "$tables/argc.txt" ] && [ -f "$tables/symmap.txt" ] && [ -f "$tables/rewrite_syms.txt" ] \
  && [ -f "$tables/import_args.txt" ] || python3 "$root/tools/diff/build_argc.py" >&2
[ -f "$tables/thunks.txt" ] && [ -f "$tables/tail_stubs.txt" ] || python3 "$root/tools/diff/build_thunks.py" >&2
[ -f "$tables/argmask.txt" ] || python3 "$root/tools/diff/build_argmask.py" >&2
[ -f "$tables/retmask.txt" ] || python3 "$root/tools/diff/build_retmask.py" >&2
exec "$bin" "$@"
