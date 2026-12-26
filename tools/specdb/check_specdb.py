#!/usr/bin/env python3
"""Validate on-disc SpecDB GTDB/GTID/GTST files extracted from GT.VOL.

Usage: python3 tools/specdb/check_specdb.py [specdb_dir]
Default directory: extracted/vol/specdb/GT_PSP_JP2817
"""
import os
import struct
import sys

GTDB = 0x42445447
GTID = 0x44495447
GTST = 0x54535447
DINF = 0x464E4944


def check_dbt(path, raw, stats):
    magic, flags, units, rows, row_size = struct.unpack_from("<IHHII", raw, 0)
    assert magic == GTDB, "bad magic"
    assert units == 8, "header units != 8"
    assert flags in (1, 3), f"unexpected flags {flags}"
    stats["dbt_flags"][flags] += 1
    stats["dbt_rows"] += rows
    stats["dbt_empty"] += rows == 0
    assert rows <= 0xFFFFFFFF and row_size <= 0x10000
    if rows == 0:
        assert len(raw) == 32, "empty GTDB skeleton size != 32"
        return
    tail = 16 + rows * 8
    assert tail + 8 <= len(raw)
    a1, code_count = struct.unpack_from("<II", raw, tail)
    assert a1 == 0x208 + code_count * 8, "A1/symbol-block size mismatch"
    direct = tail + 8
    codebook = tail + 0x208
    assert codebook + code_count * 8 <= len(raw)
    lookup = {}
    code_by_byte = {}
    for i in range(256):
        sym, width = raw[direct + i * 2], raw[direct + i * 2 + 1]
        if width:
            code_by_byte[i] = (sym, width)
    for i in range(code_count):
        p = codebook + i * 8
        width, sym, pad, value = struct.unpack_from("<BBHI", raw, p)
        assert pad == 0
        lookup[(width, value)] = sym
    t2 = tail + a1
    assert t2 + 8 <= len(raw)
    a2, template_count = struct.unpack_from("<II", raw, t2)
    assert a2 == 8 + template_count * row_size, "A2/template-block size mismatch"
    assert template_count <= 64
    templates = t2 + 8
    row_base = t2 + a2
    assert row_base <= len(raw)
    keys = []
    offsets = []
    for i in range(rows):
        key, offset = struct.unpack_from("<II", raw, 16 + i * 8)
        keys.append(key)
        offsets.append(offset)
        assert row_base + offset < len(raw)
    assert all(keys[i] <= keys[i + 1] for i in range(rows - 1))
    assert all(offsets[i] <= offsets[i + 1] for i in range(rows - 1))
    modes = stats["dbt_modes"]
    for i in range(rows):
        start = row_base + offsets[i]
        end = row_base + offsets[i + 1] if i + 1 < rows else len(raw)
        count = raw[start]
        assert count > 0
        desc = bytearray()
        bitpos = 0
        for _ in range(count):
            p = start + 1 + (bitpos >> 3)
            chunk = raw[p:p + 4]
            if len(chunk) < 4:
                chunk = chunk + b"\0" * (4 - len(chunk))
            window = (chunk[0] | chunk[1] << 8 | chunk[2] << 16 | chunk[3] << 24) >> (bitpos & 7)
            direct_entry = code_by_byte.get(window & 0xFF)
            if direct_entry is not None:
                sym, width = direct_entry
            else:
                sym = None
                width = 0
                for w in range(9, 33):
                    mask = (1 << w) - 1 if w < 32 else 0xFFFFFFFF
                    sym = lookup.get((w, window & mask))
                    if sym is not None:
                        width = w
                        break
                assert sym is not None, f"no symbol at row {i} bit {bitpos}"
            assert 0 < width <= 32, f"bad symbol width {width} in {path} row {i}"
            desc.append(sym)
            bitpos += width
        used = (bitpos + 7) // 8
        assert start + 1 + used <= end, "encoded row exceeds next row offset"
        mode = desc[0] >> 6
        index = desc[0] & 0x3F
        assert mode in (0, 1, 2), "bad descriptor mode"
        modes[mode] += 1
        if mode == 0:
            assert count == 1 and index < template_count
        elif mode == 1:
            assert count == 1 + row_size
        else:
            mask_bytes = (row_size + 7) // 8
            assert count >= 1 + mask_bytes
            mask = desc[1:1 + mask_bytes]
            repl = sum(bin(b).count("1") for b in mask)
            assert count == 1 + mask_bytes + repl
            assert index < template_count


def check_idi(path, raw, stats):
    magic, count, reserved, table_id = struct.unpack_from("<IIII", raw, 0)
    assert magic == GTID
    assert reserved == 0
    assert table_id == 0xFFFFFFFF or 0 <= table_id < 44
    assert len(raw) == 16 + count * 8 + (len(raw) - (16 + count * 8))
    base = 16 + count * 8
    assert base <= len(raw)
    stats["idi_entries"] += count
    entries = []
    for i in range(count):
        off, key = struct.unpack_from("<II", raw, 16 + i * 8)
        p = base + off
        assert p + 2 <= len(raw)
        ln = struct.unpack_from("<H", raw, p)[0]
        assert ln >= 1 and p + 2 + ln <= len(raw)
        text = raw[p + 2:p + 2 + ln - 1]
        assert raw[p + 2 + ln - 1] == 0
        entries.append((len(text), text, off, key))
    assert all((entries[i][0], entries[i][1]) <= (entries[i + 1][0], entries[i + 1][1])
               for i in range(count - 1)), "GTID not ordered by (len, bytes)"
    if count:
        assert entries[0][2] == 0, "first GTID string offset != 0"
        cursor = 0
        for length, _, off, _ in entries:
            assert off == cursor, f"unexpected GTID string gap at {off} vs {cursor}"
            cursor += (2 + length + 1 + 1) & ~1
        assert base + cursor == len(raw), f"GTID tail size {len(raw) - base - cursor}"


def check_sdb(path, raw, stats):
    magic, count, version, flags = struct.unpack_from("<IIII", raw, 0)
    assert magic == GTST and version == 1 and flags == 0
    base = 16 + count * 4
    assert base <= len(raw)
    stats["sdb_strings"] += count
    cursor = 0
    last_off = None
    for i in range(count):
        off = struct.unpack_from("<I", raw, 16 + i * 4)[0]
        assert off == cursor, f"unexpected SDB string gap at {off} vs {cursor}"
        p = base + off
        assert p + 2 <= len(raw)
        ln = struct.unpack_from("<H", raw, p)[0]
        assert ln >= 1 and p + 2 + ln <= len(raw)
        assert raw[p + 2 + ln - 1] == 0
        cursor += (2 + ln + 1) & ~1
        last_off = off
    assert base + cursor == len(raw), f"SDB tail size {len(raw) - base - cursor}"


def check_tbi(path, raw, tbd_path, stats):
    magic, reserved, mode, flags, res2, count, maxrec, ver = struct.unpack_from("<IIIIIIII", raw, 0)
    assert magic == GTST and reserved == 0 and mode == 2 and flags == 0 and res2 == 0xFFFFFFFF
    assert ver == 0xB01
    assert len(raw) == 32 + count * 16, "mode2 TBI size mismatch"
    assert os.path.exists(tbd_path), "missing paired .tbd"
    tbd = open(tbd_path, "rb").read()
    entries = [struct.unpack_from("<IIII", raw, 32 + i * 16) for i in range(count)]
    keys = [e[0] for e in entries]
    assert all(keys[i] < keys[i + 1] for i in range(count - 1)), "TBI keys not sorted"
    assert all(e[3] == 0 for e in entries), "TBI reserved != 0"
    assert all(e[1] + e[2] <= len(tbd) for e in entries), "TBI data slice out of .tbd"
    assert max((e[2] for e in entries), default=0) == maxrec
    total = sum(e[2] for e in entries)
    assert total == len(tbd), f"TBD size {len(tbd)} != sum slices {total}"
    # Validate contiguous layout: entries are slices of the .tbd blob.
    assert all(entries[i][1] + entries[i][2] == entries[i + 1][1]
               for i in range(count - 1)), "TBI slices not contiguous"
    assert entries[0][1] == 0 and entries[-1][1] + entries[-1][2] == len(tbd)
    stats["tbi_entries"] += count


def main():
    d = sys.argv[1] if len(sys.argv) > 1 else "extracted/vol/specdb/GT_PSP_JP2817"
    stats = {
        "dbt": 0, "idi": 0, "sdb": 0, "tbi": 0, "dinf": 0,
        "dbt_rows": 0, "dbt_empty": 0, "dbt_flags": {1: 0, 3: 0},
        "dbt_modes": {0: 0, 1: 0, 2: 0}, "idi_entries": 0,
        "sdb_strings": 0, "tbi_entries": 0,
    }
    files = sorted(os.listdir(d))
    for f in files:
        p = os.path.join(d, f)
        raw = open(p, "rb").read()
        if f.endswith(".dbt"):
            check_dbt(p, raw, stats)
            stats["dbt"] += 1
        elif f.endswith(".idi"):
            check_idi(p, raw, stats)
            stats["idi"] += 1
        elif f.endswith(".sdb"):
            check_sdb(p, raw, stats)
            stats["sdb"] += 1
        elif f.endswith(".tbi"):
            check_tbi(p, raw, p[:-4] + ".tbd", stats)
            stats["tbi"] += 1
        elif f == "DISABLED_CAR":
            assert len(raw) == 8 and struct.unpack_from("<I", raw, 0)[0] == DINF
            stats["dinf"] += 1
    print("OK", d, "files=%d" % len(files), stats)


if __name__ == "__main__":
    main()
