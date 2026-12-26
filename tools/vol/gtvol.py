#!/usr/bin/env python3
"""Read/extract Gran Turismo PSP GT.VOL volumes (EU UCES01245, format 0x71D319F3).


Commands:
  from-iso <iso> <out_vol>       copy GT.VOL out of the ISO by ISO9660 directory record
  info <vol>                     print volume header/TOC summary
  list <vol> [--by-offset]       print entries as TSV (path, offset, compressed, zsize, usize)
  extract <vol> <out_dir>        unpack every TOC entry
"""
import argparse
import os
import struct
import sys
import zlib

BLOCK = 0x800
SECTOR = 2048
MAGIC = 0x71D319F3

# 256-byte substitution/keystream table used for the header, TOC and file XOR.
# It is a permutation of 0..255; the same bytes are embedded in the EBOOT.
SBOX = bytes([
    0x00, 0x06, 0x86, 0x57, 0x97, 0x69, 0x6C, 0xB5, 0xBD, 0xD6, 0xBE, 0x34, 0xC2, 0x35, 0xCE, 0xFA,
    0x0E, 0x7E, 0x2F, 0xD0, 0x9A, 0x8E, 0xB4, 0x82, 0x25, 0x58, 0x1F, 0x6D, 0x90, 0xF5, 0x8B, 0xA5,
    0xE5, 0x96, 0x56, 0xFF, 0x3B, 0x2B, 0x6B, 0xAE, 0x98, 0x32, 0x2D, 0x60, 0x45, 0xFE, 0x81, 0xA7,
    0xEC, 0x1B, 0xDA, 0xC9, 0xDC, 0x3C, 0x52, 0xF9, 0x7B, 0x04, 0x63, 0xC6, 0xDB, 0xCA, 0x1C, 0x3D,
    0xD1, 0x7A, 0xFD, 0x6F, 0xF1, 0xCD, 0x9C, 0x4D, 0x78, 0x74, 0x0D, 0x40, 0x51, 0x8D, 0x64, 0x5C,
    0xCB, 0x49, 0xF8, 0x39, 0x24, 0x30, 0x3A, 0xE2, 0x22, 0x61, 0xA4, 0x89, 0x09, 0x65, 0xAD, 0x1D,
    0xEF, 0x4E, 0xC8, 0xB8, 0x10, 0xA2, 0xDF, 0x0F, 0xFB, 0x66, 0x54, 0xA6, 0x1E, 0x11, 0x73, 0x62,
    0x13, 0x21, 0x46, 0xB9, 0x33, 0x9D, 0x88, 0xB2, 0xE3, 0x37, 0x0C, 0x4F, 0x84, 0x3E, 0xF0, 0x16,
    0x70, 0x36, 0xDE, 0x8A, 0x1A, 0xEE, 0x28, 0xBC, 0x9F, 0x05, 0x80, 0x67, 0x4A, 0x7C, 0xE0, 0x53,
    0x2E, 0xE7, 0xA3, 0x6A, 0xFC, 0x03, 0x41, 0x6E, 0xD8, 0x14, 0x38, 0xBB, 0xF6, 0xEB, 0x19, 0xAC,
    0x48, 0xD4, 0x27, 0x44, 0xC4, 0x08, 0x95, 0x07, 0x43, 0xD5, 0x18, 0x26, 0xF4, 0x20, 0x75, 0x77,
    0xC0, 0xA1, 0x99, 0x0B, 0xC3, 0x85, 0xE1, 0xBA, 0x4C, 0xB3, 0x9B, 0x47, 0x23, 0xAF, 0x8C, 0x72,
    0x68, 0xA8, 0xCC, 0xC7, 0xAB, 0x5F, 0x5D, 0x93, 0x3F, 0x5E, 0x87, 0x9E, 0xCF, 0xD7, 0xB0, 0x4B,
    0x76, 0xD9, 0x71, 0x31, 0xB6, 0x7D, 0x50, 0x0A, 0x5B, 0xE8, 0x83, 0x2A, 0xB7, 0x7F, 0xDD, 0x59,
    0xC5, 0x79, 0x5A, 0xF7, 0xA9, 0xE9, 0xD2, 0xED, 0xE6, 0xBF, 0xF3, 0xB1, 0x29, 0x01, 0x12, 0xAA,
    0x91, 0x92, 0xF2, 0x15, 0xE4, 0xD3, 0x17, 0x42, 0x02, 0xA0, 0x8F, 0xC1, 0x2C, 0x94, 0x55, 0xEA,
])


def xor_sbox(data, abs_offset):
    off = abs_offset & 0xFF
    key = SBOX[off:] + SBOX[:off]
    reps, rem = divmod(len(data), 256)
    key = key * reps + key[:rem]
    return (int.from_bytes(data, "little") ^ int.from_bytes(key, "little")).to_bytes(len(data), "little")


class Volume:
    def __init__(self, path):
        self.path = path
        with open(path, "rb") as f:
            raw_header = f.read(BLOCK)
            if len(raw_header) < BLOCK:
                raise ValueError("short header block")
            if struct.unpack_from("<I", raw_header, 0)[0] != MAGIC:
                magic = struct.unpack_from("<I", raw_header, 0)[0]
                raise ValueError(f"not a GT.VOL (magic 0x{magic:08x})")
            fields = struct.unpack_from("<8I", raw_header[4:0x24].translate(SBOX), 0)
            (deadbeef, self.serial_date, self.reserved,
             toc_block, data_block, self.folder_count,
             toc_length, self.total_chunks) = fields
            self.toc_offset = (1 + toc_block) * BLOCK
            self.data_offset = (1 + toc_block + data_block) * BLOCK
            self.toc_length = toc_length
            self.total_data_size = self.total_chunks * 0x10000
            self.file_size = os.path.getsize(path)
            f.seek(self.toc_offset)
            self.toc = f.read(toc_length).translate(SBOX)
        if self.folder_count < 2:
            raise ValueError("bad folder count")
        self.boundaries = [struct.unpack_from("<H", self.toc, i * 2)[0]
                           for i in range(self.folder_count)]
        if self.boundaries[-1] * 0x40 != self.toc_length:
            raise ValueError("TOC boundary table does not end at ToC length")
        self.entries = []
        self.dirs = []
        self.pages_visited = []
        self._walk(0, "")
        if len(set(self.pages_visited)) != self.folder_count - 1:
            raise ValueError("TOC walk did not visit every page")

    def _page_bytes(self, page_index):
        start = self.boundaries[page_index] * 0x40
        end = self.boundaries[page_index + 1] * 0x40
        return self.toc, start, end

    def _walk(self, page_index, prefix):
        if page_index in self.pages_visited:
            raise ValueError(f"page {page_index} referenced twice")
        self.pages_visited.append(page_index)
        toc, start, end = self._page_bytes(page_index)
        v = toc[start] | ((toc[start + 1] & 0x0F) << 8)
        is_index = v & 1
        count = v >> 1
        p = start + (12 * count + 7) // 8
        if p > end:
            raise ValueError(f"page {page_index} header overruns page")
        if is_index:
            for _ in range(count):
                hi = toc[p]; p += 1
                n = _read_varint(toc, p)
                p = n[0]
                key = toc[p:p + n[1]].decode("latin-1"); p += n[1]
                lo = toc[p]; p += 1
                self._walk((hi << 8) | lo, prefix)
        else:
            for _ in range(count):
                hdr = toc[p]; p += 1
                typ = hdr & 1
                compressed = (hdr >> 1) & 1
                major = hdr >> 2
                n = _read_varint(toc, p)
                p, name = n[0], toc[n[0]:n[0] + n[1]].decode("latin-1")
                p += n[1]
                path = f"{prefix}/{name}" if prefix else name
                if typ:
                    lo = toc[p]; p += 1
                    self.dirs.append(path)
                    self._walk((major << 8) | lo, path)
                else:
                    n = _read_varint(toc, p); p = n[0]
                    byte_offset = n[1] * 0x40
                    if compressed:
                        n = _read_varint(toc, p); p = n[0]
                        csize = n[1]
                        n = _read_varint(toc, p); p = n[0]
                        usize = n[1]
                    else:
                        n = _read_varint(toc, p); p = n[0]
                        usize = n[1]
                        csize = usize
                    self.entries.append((path, byte_offset, bool(compressed), csize, usize))
            if p > end:
                raise ValueError(f"page {page_index} entries overrun page")

    def raw_file(self, entry, fh=None):
        path, byte_offset, compressed, csize, usize = entry
        close = fh is None
        if close:
            fh = open(self.path, "rb")
        try:
            abs_offset = self.data_offset + byte_offset
            fh.seek(abs_offset)
            raw = fh.read(csize)
            if len(raw) != csize:
                raise ValueError(f"short read for {path}")
            data = xor_sbox(raw, abs_offset)
            if compressed:
                magic, neg = struct.unpack_from("<II", data, 0)
                if magic != 0xFFF7EEC5:
                    raise ValueError(f"{path}: bad compressed magic 0x{magic:08x}")
                if (neg + usize) & 0xFFFFFFFF:
                    raise ValueError(f"{path}: size complement mismatch")
                data = zlib.decompress(data[8:], -15)
                if len(data) != usize:
                    raise ValueError(f"{path}: inflated {len(data)} != {usize}")
            elif len(data) != usize:
                raise ValueError(f"{path}: size mismatch")
            return data
        finally:
            if close:
                fh.close()


def _read_varint(buf, p):
    b = buf[p]; p += 1
    val = b & 0x7F
    while b & 0x80:
        val = (val + 1) << 7
        b = buf[p]; p += 1
        val += b & 0x7F
    return p, val


def iso_path(iso_path_str, target):
    """Find (extent_lba, size) for target in an ISO9660 image."""
    target_parts = [x for x in target.strip("/").split("/") if x]
    with open(iso_path_str, "rb") as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        if pvd[1:6] != b"CD001":
            raise ValueError("not an ISO9660 image")
        rec = pvd[156:156 + 34]
        lba = struct.unpack_from("<I", rec, 2)[0]
        length = struct.unpack_from("<I", rec, 10)[0]
        for part in target_parts:
            f.seek(lba * SECTOR)
            dir_data = f.read(length)
            pos = 0
            found = None
            while pos < len(dir_data):
                reclen = dir_data[pos]
                if reclen == 0:
                    pos = (pos // SECTOR + 1) * SECTOR
                    continue
                name_len = dir_data[pos + 32]
                name = dir_data[pos + 33:pos + 33 + name_len].split(b";", 1)[0]
                flags = dir_data[pos + 25]
                if name not in (b"\x00", b"\x01") and name.decode("latin-1").lower() == part.lower():
                    found = (struct.unpack_from("<I", dir_data, pos + 2)[0],
                             struct.unpack_from("<I", dir_data, pos + 10)[0], flags)
                    break
                pos += reclen
            if not found:
                raise FileNotFoundError(target)
            lba, length, flags = found
            if part != target_parts[-1] and not (flags & 2):
                raise ValueError(f"{part} is not a directory")
        return lba, length


def cmd_from_iso(args):
    lba, length = iso_path(args.iso, "PSP_GAME/USRDIR/GT.VOL")
    print(f"GT.VOL extent: sector {lba}, size {length}")
    os.makedirs(os.path.dirname(os.path.abspath(args.out)) or ".", exist_ok=True)
    with open(args.iso, "rb") as src, open(args.out, "wb") as dst:
        src.seek(lba * SECTOR)
        rem = length
        while rem:
            chunk = src.read(min(rem, 1 << 20))
            if not chunk:
                raise ValueError("short read from ISO")
            dst.write(chunk)
            rem -= len(chunk)
    print(f"wrote {args.out} ({length} bytes)")


def cmd_info(args):
    v = Volume(args.vol)
    print(f"magic: 0x{MAGIC:08x}")
    print(f"serial_date: {v.serial_date}")
    print(f"toc_offset: 0x{v.toc_offset:x}  toc_length: 0x{v.toc_length:x}")
    print(f"data_offset: 0x{v.data_offset:x}  data_size: 0x{v.total_data_size:x}")
    print(f"folder_count: {v.folder_count}  pages: {v.folder_count - 1}  dirs: {len(v.dirs)}  files: {len(v.entries)}")
    print(f"compressed: {sum(1 for e in v.entries if e[2])}  uncompressed: {sum(1 for e in v.entries if not e[2])}")
    print(f"file_size: {v.file_size}  data_end: {v.data_offset + v.total_data_size}")


def cmd_list(args):
    v = Volume(args.vol)
    entries = sorted(v.entries, key=lambda e: e[1]) if args.by_offset else v.entries
    for path, off, comp, csize, usize in entries:
        print(f"{path}\t{off}\t{int(comp)}\t{csize}\t{usize}")


def cmd_extract(args):
    v = Volume(args.vol)
    os.makedirs(args.out_dir, exist_ok=True)
    with open(v.path, "rb") as fh:
        for i, entry in enumerate(v.entries):
            path = entry[0]
            dst = os.path.join(args.out_dir, *path.split("/"))
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            data = v.raw_file(entry, fh)
            with open(dst, "wb") as out:
                out.write(data)
            if (i + 1) % 2000 == 0:
                print(f"  {i + 1}/{len(v.entries)}", file=sys.stderr)
    print(f"extracted {len(v.entries)} files from {os.path.basename(v.path)}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("from-iso")
    p.add_argument("iso"); p.add_argument("out"); p.set_defaults(func=cmd_from_iso)
    p = sub.add_parser("info")
    p.add_argument("vol"); p.set_defaults(func=cmd_info)
    p = sub.add_parser("list")
    p.add_argument("vol"); p.add_argument("--by-offset", action="store_true"); p.set_defaults(func=cmd_list)
    p = sub.add_parser("extract")
    p.add_argument("vol"); p.add_argument("out_dir"); p.set_defaults(func=cmd_extract)
    args = ap.parse_args()
    args.func(args)


if __name__ == "__main__":
    main()
