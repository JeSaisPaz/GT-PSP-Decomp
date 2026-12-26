#!/usr/bin/env bash
# Snapshot the whole working tree (tracked + untracked, honouring .gitignore) as a
# commit under refs/snapshots/<UTC stamp>, without touching HEAD, the index or files.
# Diff a file against a snapshot:  git diff refs/snapshots/<stamp> -- <path>
# Restore one file:                git show refs/snapshots/<stamp>:<path> > <path>
set -euo pipefail
cd "$(dirname "$0")/.."
label=${1:-manual}
stamp=$(date -u +%Y%m%dT%H%M%SZ)
idx=$(mktemp)
trap 'rm -f "$idx"' EXIT
export GIT_INDEX_FILE=$idx
git read-tree HEAD
git add -A
# Agent generators/scripts live under the ignored work/; keep them (small text only).
# Third-party clones (nested git repos) are skipped.
nested=$(find work -mindepth 2 -maxdepth 5 -name .git -printf '%h/\n' | sed 's/[.[\*^$]/\\&/g; s/^/^/')
git ls-files -o -i --exclude-standard -- 'work/**/*.py' 'work/**/*.sh' 'work/**/*.md' \
  | { if [ -n "$nested" ]; then grep -v -f <(printf '%s\n' "$nested"); else cat; fi; } \
  | while IFS= read -r f; do [ "$(stat -c %s "$f")" -le 1048576 ] && printf '%s\0' "$f"; done \
  | xargs -0 -r git add -f --
tree=$(git write-tree)
commit=$(git commit-tree "$tree" -p HEAD -m "snapshot $stamp: $label")
git update-ref "refs/snapshots/$stamp" "$commit"
echo "refs/snapshots/$stamp $commit ($label)"
