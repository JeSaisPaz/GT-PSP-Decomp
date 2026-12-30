#!/bin/sh
# Snapshots of the database (consistent while the server runs), and one copy of each stored
# package, icon and picture of a page or post: they are written once and never changed. Not of
# packages above 256 MiB, which only mods with tracks have: the copy would lie on the same disk.
set -eu
data=${GT_DATA:-/var/lib/gt-repo}
out=${GT_BACKUP_DIR:-/var/backups/gt-repo}
keep=${GT_BACKUP_KEEP:-14}
largest=268435456
umask 077
stamp=$(date -u +%Y%m%dT%H%M%SZ)
work=$(mktemp -d "$out/.work.XXXXXX")
trap 'rm -rf "$work"' EXIT
sqlite3 "$data/repo.sqlite3" ".backup '$work/repo.sqlite3'"
[ "$(sqlite3 "$work/repo.sqlite3" 'PRAGMA integrity_check')" = ok ]
files() { # <folder>: the stored files in it, as the database names them
    for kind in mods pages posts; do
        [ ! -d "$1/$kind" ] || (cd "$1" && find "$kind" -type f)
    done
}
# The database came first: every row in it has its file.
files "$data/storage" >"$work/stored"
# Each under another name until it is whole: a copy that broke off is made again, whatever its date.
while IFS= read -r file; do
    from=$data/storage/$file to=$out/$file
    size=$(stat -c %s "$from" || true)
    [ "${size:-0}" -le "$largest" ] || continue
    [ -f "$to" ] && [ "$(stat -c %s "$to")" = "$size" ] && continue
    mkdir -p "${to%/*}"
    if cp -p "$from" "$to.part"; then
        mv "$to.part" "$to"
    elif [ -e "$from" ]; then
        exit 1
    fi # else the server has just purged it
done <"$work/stored"
# Purged files leave the copy too. Never on the word of an empty database: that is a lost one.
if [ "$(sqlite3 "$work/repo.sqlite3" 'SELECT EXISTS (SELECT 1 FROM users)')" = 1 ]; then
    sqlite3 "$work/repo.sqlite3" "SELECT package_path FROM mod_versions WHERE package_path != ''
        UNION ALL SELECT path FROM pictures" >"$work/kept"
    files "$out" >"$work/copied"
    while IFS= read -r file; do
        name=$file
        case $file in mods/*.png) name=${file%.png}.gtmod ;; esac # an icon stays with its package
        grep -qxF "$name" "$work/kept" || rm -- "$out/$file"
    done <"$work/copied"
fi
tar -C "$work" -czf "$work/backup.tar.gz" repo.sqlite3
mv "$work/backup.tar.gz" "$out/gt-repo-$stamp.tar.gz"
find "$out" -maxdepth 1 -name 'gt-repo-*.tar.gz' | sort -r | tail -n "+$((keep + 1))" | xargs -r rm --
