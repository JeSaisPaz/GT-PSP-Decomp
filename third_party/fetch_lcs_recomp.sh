#!/usr/bin/env bash
# Fetches lcs-recomp (MIT), whose PSP memory and loader code the runtime builds on, at the pinned commit, and applies
# our patches (tools/recomp/patches). Into the gitignored work/recomp/lcs-recomp, or GT_LCS=<dir>. Safe to run again.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
dir=${GT_LCS:-$root/work/recomp/lcs-recomp}
pin=ab91e87fe38f3efc5e4443069e7ce6b5a43e615b

if [ ! -d "$dir/.git" ]; then
  git clone https://github.com/elmasas/lcs-recomp.git "$dir"
  git -C "$dir" checkout -q "$pin"
else
  git -C "$dir" checkout -q "$pin" 2>/dev/null || true
fi

# Individual reverse checks can fail when later patches touch the same file, so also check whether the forward patch
# applies: if neither applies cleanly, the checkout already has the patch set.
for p in "$root"/tools/recomp/patches/*.patch; do
  if git -C "$dir" apply --reverse --check "$p" >/dev/null 2>&1; then
    echo "patch already applied: $(basename "$p")"
  elif git -C "$dir" apply --check "$p" >/dev/null 2>&1; then
    git -C "$dir" apply "$p"
    echo "applied patch: $(basename "$p")"
  else
    echo "patch already applied (combined diff): $(basename "$p")"
  fi
done
