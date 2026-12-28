#!/bin/sh
# Snapshots of the database (consistent while the server runs), and one copy of each stored
# package and icon: they are written once and never changed.
set -eu
data=${GT_DATA:-/var/lib/gt-repo}
out=${GT_BACKUP_DIR:-/var/backups/gt-repo}
keep=${GT_BACKUP_KEEP:-14}
umask 077
stamp=$(date -u +%Y%m%dT%H%M%SZ)
work=$(mktemp -d "$out/.work.XXXXXX")
trap 'rm -rf "$work"' EXIT
sqlite3 "$data/repo.sqlite3" ".backup '$work/repo.sqlite3'"
[ "$(sqlite3 "$work/repo.sqlite3" 'PRAGMA integrity_check')" = ok ]
# The database came first: every row in it has its file.
if [ -d "$data/storage/mods" ]; then
    (cd "$data/storage" && find mods -type f) >"$work/stored"
    # Each under another name until it is whole: a copy that broke off is made again, whatever its date.
    while IFS= read -r file; do
        from=$data/storage/$file to=$out/$file
        [ -f "$to" ] && [ "$(stat -c %s "$to")" = "$(stat -c %s "$from" || true)" ] && continue
        mkdir -p "${to%/*}"
        if cp -p "$from" "$to.part"; then
            mv "$to.part" "$to"
        elif [ -e "$from" ]; then
            exit 1
        fi # else the server has just purged it
    done <"$work/stored"
fi
# Purged packages leave the copy too. Never on the word of an empty database: that is a lost one.
if [ -d "$out/mods" ] && [ "$(sqlite3 "$work/repo.sqlite3" 'SELECT EXISTS (SELECT 1 FROM users)')" = 1 ]; then
    sqlite3 "$work/repo.sqlite3" "SELECT package_path FROM mod_versions WHERE package_path != ''" >"$work/kept"
    (cd "$out" && find mods -type f) | while IFS= read -r file; do
        package=${file%.png}
        [ "$package" = "$file" ] || package=$package.gtmod
        grep -qxF "$package" "$work/kept" || rm -- "$out/$file"
    done
fi
tar -C "$work" -czf "$work/backup.tar.gz" repo.sqlite3
mv "$work/backup.tar.gz" "$out/gt-repo-$stamp.tar.gz"
find "$out" -maxdepth 1 -name 'gt-repo-*.tar.gz' | sort -r | tail -n "+$((keep + 1))" | xargs -r rm --
