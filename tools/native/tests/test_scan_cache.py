#!/usr/bin/env python3
"""scan_cache: a folder is scanned again only when one of its objects or inputs changed."""
import os
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import scan_cache


def scan(items):
    log = Path(items[0][0]).parent / "scans"
    log.write_text(log.read_text() + "x" if log.exists() else "x")
    return [(Path(obj).read_text(), extra) for obj, extra in items]


with tempfile.TemporaryDirectory() as tmp:
    objs = [Path(tmp) / d / "o.o" for d in ("a", "b")]
    for o in objs:
        o.parent.mkdir()
        o.write_text("1")
        os.utime(o, ns=(1, 1))

    def run(extra=None):
        parts = scan_cache.by_folder(scan, [(str(o), extra) for o in objs], Path(tmp) / "cache", 2)
        return [p[0] for p in parts], [len((o.parent / "scans").read_text()) for o in objs]

    assert run() == ([("1", None), ("1", None)], [1, 1])
    assert run() == ([("1", None), ("1", None)], [1, 1])
    objs[1].write_text("2")  # same size, newer
    assert run() == ([("1", None), ("2", None)], [1, 2])
    assert run("refs") == ([("1", "refs"), ("2", "refs")], [2, 3])
print("test_scan_cache: PASS")
