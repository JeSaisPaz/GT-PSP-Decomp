#!/usr/bin/env python3
import sys

repo, dump, expected_file, new_file = sys.argv[1:5]
sys.path.insert(0, repo + "/tools/vol")
import gtvol

orig = gtvol.Volume(repo + "/extracted/iso/PSP_GAME/USRDIR/GT.VOL")
mod = gtvol.Volume(dump)
target = "textdata/gt5m/buy_car/cardata/amuse000.xml"
new_path = "textdata/mod_added/probe.txt"

omap = {e[0]: e for e in orig.entries}
mmap = {e[0]: e for e in mod.entries}
assert len(omap) == 21211
assert len(mmap) == len(omap) + 1
for path, e in omap.items():
    if path == target:
        continue
    assert path in mmap, path
    assert mmap[path][1:] == e[1:], path

expected = open(expected_file, "rb").read()
ne = mmap[target]
assert ne[2] is True
assert ne[4] == len(expected)
assert mod.raw_file(ne) == expected

assert new_path in mmap
added = mmap[new_path]
assert added[2] is False
assert mod.raw_file(added) == open(new_file, "rb").read()

checked = 0
with open(orig.path, "rb") as fo, open(mod.path, "rb") as fm:
    for e in orig.entries:
        path = e[0]
        if path == target:
            continue
        assert mod.raw_file(mmap[path], fm) == orig.raw_file(e, fo), path
        checked += 1
if checked != 21210:
    raise SystemExit(1)
print("ok", len(mmap), checked)
