#!/usr/bin/env bash
# G1 gate for rewrite folders after `gt-ptr32 transform`:
#   1. psp-gcc output of every .c is byte-identical to the committed (HEAD) version;
#   2. layout parity (psp-gcc vs gcc -m64) of the folder header is 0 diffs;
#   3. rewrite/check.sh <folder> is green (both targets).
# Folders run in parallel and HEAD psp-gcc objects are cached under
# work/x64/ptr32/objcache/ keyed by a SHA-256 of (preprocessed source + flags + compiler path).
# Usage: tools/ptr32/gate.sh <folder>... [--jobs N]   (run from the repo root of the tree being transformed)
set -euo pipefail
if [ $# -lt 1 ]; then
  echo "usage: tools/ptr32/gate.sh <folder>... [--jobs N]" >&2
  exit 2
fi
root=$(git rev-parse --show-toplevel)
cd "$root"
bin=${GT_PTR32_BIN:-}
if [ -z "$bin" ]; then
  if [ -x "$root/rust/target/release/gt-ptr32" ]; then
    bin="$root/rust/target/release/gt-ptr32"
  else
    cargo build --release --manifest-path "$root/rust/Cargo.toml" -p ptr32 >/dev/null
    bin="$root/rust/target/release/gt-ptr32"
  fi
fi
exec "$bin" gate "$@"
