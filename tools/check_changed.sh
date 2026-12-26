#!/usr/bin/env bash
# check.sh on what changed since a revision: whole folders whose headers changed, otherwise only the
# changed .c files (tracked and untracked), in parallel chunks. Prints failures and a total.
# Usage: tools/check_changed.sh [rev]   (default HEAD; JOBS defaults to 12)
set -uo pipefail
cd "$(git rev-parse --show-toplevel)"
rev=${1:-HEAD}
changed=$( { git diff --name-only --diff-filter=d "$rev" -- rewrite; git ls-files --others --exclude-standard -- rewrite; } | sort -u)
hdr_dirs=$(printf '%s\n' "$changed" | grep -E '^rewrite/[^/]+/[^/]+\.h$' | cut -d/ -f2 | sort -u)
if printf '%s\n' "$hdr_dirs" | grep -qx include; then
  # shared headers reach every folder: full tree
  echo "rewrite/include changed: checking the whole tree"
  hdr_dirs=$(cd rewrite && ls -d */ | tr -d / | grep -vx include)
fi
units=$( { printf '%s\n' "$hdr_dirs";
           printf '%s\n' "$changed" | grep -E '^rewrite/[^/]+/[^/]+\.c$' | grep -vFf <(printf 'rewrite/%s/\n' $hdr_dirs) ; } | grep -v '^$')
[ -n "$units" ] || { echo "nothing changed under rewrite/ since $rev"; exit 0; }
# a chunk that dies before its summary line (killed, set -e) must not read as green
printf '%s\n' "$units" | xargs -P "${JOBS:-12}" -n 8 sh -c 'out=$(bash rewrite/check.sh "$@" 2>&1); printf "%s\n" "$out"; printf "%s\n" "$out" | grep -q "^files=" || echo "FAIL chunk died: $*"' sh 2>&1 | grep -E '^FAIL|^files=' \
  | awk '/^files=/{split($1,a,"="); split($2,b,"="); f+=a[2]; e+=b[2]; next} {print; bad++} END{print "files=" f+0 " failures=" e+0; exit (e>0 || bad>0)}'
