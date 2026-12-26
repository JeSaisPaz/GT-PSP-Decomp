#!/usr/bin/env python3
"""Makes runtime/ge/hdtex_uces01245.inc: which picture of Hanz0's pack replaces which texture of the game.
Only names and hashes go into it.

The pack names a picture by PPSSPP's hashes. We do not read PPSSPP: tools/hdtex/probe (a PSP program of ours)
draws every palette of the game and every texture without one, PPSSPP with "save new textures" names what it
saw, and the address in each name says which record it was. The names have 24 hex digits: address, palette
part, data part. Observed on the probe and checked against captures of the running game:
  - with a palette, the pack leaves address and data out; the palette part is a hash of the loaded bytes XOR
    the CLUT format word XOR the texture's size (log2 height << 8 | log2 width). So each palette is drawn once,
    16x16, and the other sizes follow.
  - without one, the palette part is the size and the data part a hash of the data.

  make.py BUILD PACK.zip VOLDIR WORK PROBE_DIR PPSSPP_APPDIR PPSSPP_INI XVFB_DIR [DUMP...]

BUILD is a gt_native build folder (for ge/libge.a), VOLDIR the disc's unpacked volume, PROBE_DIR the built
probe (hdprobe.prx, UMD.SFO), DUMP folders that GT_HD_DUMP wrote while playing (palettes made at run time) or
that PPSSPP saved while running the game (their names are checked against the probe: the self-test). WORK keeps
everything computed. Needs pspdev to build the probe, PPSSPP and Xvfb; run it under tools/heavy.sh.
"""
import os
import re
import shutil
import struct
import subprocess
import sys
import time
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CHUNK = 16 << 20  # probe.c holds 17 MiB
M64 = (1 << 64) - 1


def hash_bytes(data):
    """runtime/ge/texture.cpp hash_bytes."""
    def mix(h, v):
        h ^= (v + 0x9E3779B97F4A7C15 + ((h << 6) & M64) + (h >> 2)) & M64
        return (h * 0xFF51AFD7ED558CCD) & M64
    h = 0xCBF29CE484222325
    whole = len(data) // 8 * 8
    for (word,) in struct.iter_unpack("<Q", data[:whole]):
        h = mix(h, word)
    return mix(h, int.from_bytes(data[whole:], "little") ^ len(data))


def palette_record(fmt, clut_word, clut):
    """A record that shows a palette: indices 0..n-1 over 16x16 texels of the palette's own format."""
    entries = len(clut) // (4 if clut_word & 3 == 3 else 2)
    if fmt == 4:
        width, stride = 16, 32
        row = bytes((x % min(entries, 16)) | ((x + 1) % min(entries, 16)) << 4 for x in range(0, 16, 2))
        data = (row + bytes(8)) * 16
    else:
        width, stride = 16, 16
        size = {5: 1, 6: 2, 7: 4}[fmt]
        data = b"".join((i % min(entries, 256)).to_bytes(size, "little") for i in range(256))
    return (fmt, 0, clut_word, len(clut) // 32, width.bit_length() - 1, 4, stride), clut, data


def read_records(work, dumps):
    """(head, clut, data, our key) of everything to draw: the disc's records, then palettes seen playing."""
    keys = iter((work / "keys.tsv").read_text().split())
    out, seen = [], set()
    disc = (work / "records.bin").read_bytes()
    at = 0
    while at < len(disc):
        *head, clut_bytes, data_bytes = struct.unpack_from("<9I", disc, at)
        at += 36
        clut, data = disc[at:at + clut_bytes], disc[at + clut_bytes:at + clut_bytes + data_bytes]
        at += clut_bytes + data_bytes
        if clut_bytes:
            key = f"p-{hash_bytes(clut):016x}-{head[2]:06x}"
            if (head[2], clut) not in seen:
                seen.add((head[2], clut))
                out.append((*palette_record(head[0], head[2], clut), key))
        else:
            out.append((tuple(head), b"", data, next(keys)))
    on_disc = sum(1 for r in out if r[1])
    for folder in dumps:
        for file in sorted(Path(folder).glob("p-*.clut")):
            raw = file.read_bytes()
            clut_word, fmt, n = struct.unpack_from("<3I", raw)
            clut = raw[12:12 + n]
            if (clut_word, clut) not in seen:
                seen.add((clut_word, clut))
                out.append((*palette_record(fmt, clut_word, clut), f"p-{hash_bytes(clut):016x}-{clut_word:06x}"))
    print(f"palettes: {on_disc} on the disc, {sum(1 for r in out if r[1]) - on_disc} more seen playing; "
          f"textures without one: {sum(1 for r in out if not r[1])}")
    return out


def chunk_bytes(records):
    """probe.bin of the records and each record's data offset."""
    head_size = 4 + 36 * len(records)
    heads, blob, offsets = [], bytearray(), []
    base = (head_size + 15) & ~15

    def put(b):
        blob.extend(bytes(-len(blob) % 16))
        at = base + len(blob)
        blob.extend(b)
        return at
    for head, clut, data, _ in records:
        clut_at = put(clut) if clut else 0
        data_at = put(data)
        heads.append(struct.pack("<9I", *head, clut_at, data_at))
        offsets.append(data_at)
    body = struct.pack("<I", len(records)) + b"".join(heads)
    return body + bytes(base - head_size) + blob, offsets


def chunks(records):
    part, size = [], 0
    for r in records:
        n = 36 + len(r[1]) + len(r[2]) + 32
        if part and size + n > CHUNK:
            yield part
            part, size = [], 0
        part.append(r)
        size += n
    if part:
        yield part


def run_probe(folder, probe, appdir, ini, display):
    """PPSSPP on folder/probe.bin until the probe says it is done; the names of the textures it saved."""
    disc, stick = folder / "disc", folder / "stick"
    # The pack's way of hashing; no pictures are loaded, so every texture is new and gets saved.
    textures = stick / "PSP/TEXTURES/UCES01245"
    for p in (disc / "PSP_GAME/SYSDIR", disc / "PSP_GAME/USRDIR", stick / "PSP/SYSTEM", textures):
        p.mkdir(parents=True, exist_ok=True)
    (textures / "textures.ini").write_text(
        "[options]\nversion = 1\nhash = quick\nignoreMipmap = false\n[games]\nUCES01245 = textures.ini\n[hashes]\n")
    shutil.copy(probe / "UMD.SFO", disc / "PSP_GAME/PARAM.SFO")
    shutil.copy(probe / "hdprobe.prx", disc / "PSP_GAME/SYSDIR/EBOOT.BIN")
    os.replace(folder / "probe.bin", disc / "PSP_GAME/USRDIR/probe.bin")
    subprocess.run(["genisoimage", "-quiet", "-iso-level", "4", "-o", folder / "probe.iso", disc], check=True)
    shutil.copy(ini, folder / "ppsspp.ini")
    env = dict(os.environ, DISPLAY=display, SDL_AUDIODRIVER="dummy", LIBGL_ALWAYS_SOFTWARE="1", ARGV0="PPSSPPSDL")
    env.pop("WAYLAND_DISPLAY", None)
    with open(folder / "log", "w") as log:
        emulator = subprocess.Popen([str(appdir / "AppRun"), f"--memstick={stick}", f"--appendconfig={folder / 'ppsspp.ini'}",
                                     "--enable-config-bool=SaveNewTextures", str(folder / "probe.iso")],
                                    cwd=folder, env=env, stdout=log, stderr=subprocess.STDOUT, start_new_session=False)
        try:
            deadline = time.time() + 900
            while not (stick / "done").exists():
                if emulator.poll() is not None or time.time() > deadline:
                    raise RuntimeError(f"the probe did not finish: {folder / 'log'}")
                time.sleep(1)
            time.sleep(5)
        finally:
            emulator.terminate()
            try:
                emulator.wait(20)
            except subprocess.TimeoutExpired:
                emulator.kill()
    base = int((stick / "base.txt").read_text(), 16)
    return base, [p.stem for p in stick.glob("PSP/TEXTURES/*/new/*.png")]


def main():
    build, pack, vol, work, probe, appdir, ini, xvfb = (Path(a).resolve() for a in sys.argv[1:9])
    dumps = sys.argv[9:]
    work.mkdir(parents=True, exist_ok=True)
    if not (work / "records.bin").exists():
        scan = work / "scan"
        subprocess.run(["g++", "-O2", "-std=c++20", f"-I{ROOT / 'runtime'}", "-o", scan, ROOT / "tools/hdtex/scan.cpp",
                        build / "ge/libge.a", "-lz", "-pthread"], check=True)
        subprocess.run([scan, vol, work], check=True)
    records = read_records(work, dumps)

    names_file = work / "names.tsv"  # "<PPSSPP name> <our key> <record has a palette>"
    if not names_file.exists():
        display = ":91"
        x = subprocess.Popen([str(xvfb / "Xvfb"), display, "-screen", "0", "960x544x24", "-nolisten", "tcp",
                              "-xkbdir", "/usr/share/X11/xkb"],
                             env=dict(os.environ, LD_LIBRARY_PATH=str(xvfb / "root/usr/lib/x86_64-linux-gnu")),
                             stdout=open(work / "xvfb.log", "w"), stderr=subprocess.STDOUT)
        lines = []
        try:
            time.sleep(1)
            for k, part in enumerate(chunks(records)):
                folder = work / "run" / str(k)
                shutil.rmtree(folder, ignore_errors=True)
                folder.mkdir(parents=True)
                body, offsets = chunk_bytes(part)
                (folder / "probe.bin").write_bytes(body)
                base, names = run_probe(folder, probe, appdir, ini, display)
                by_address = {base + at: r for at, r in zip(offsets, part)}
                found = 0
                for name in names:
                    r = by_address.get(int(name[:8], 16))
                    if r is not None and len(name) == 24:
                        lines.append(f"{name} {r[3]} {int(bool(r[1]))}")
                        found += 1
                print(f"chunk {k}: {len(part)} records, {found} named", flush=True)
                shutil.rmtree(folder / "stick")
                shutil.rmtree(folder / "disc")
                (folder / "probe.iso").unlink()
        finally:
            x.terminate()
        names_file.write_text("\n".join(lines) + "\n")

    with zipfile.ZipFile(pack) as z:
        pictures = {Path(n).stem for n in z.namelist() if n.endswith(".png")}
    table = write_table(names_file.read_text().split(), pictures, work)
    check(dumps, table[1])
    lines = ['R"MAP(', "# HD texture table for Gran Turismo (UCES01245) and the pack of Hanz0: <our key> <picture name in the pack>.",
             "# p-<hash>-<CLUT word>-<W>x<H> is a palette on a texture of that size, <W>x<H>-<hash> one texture. Names and",
             "# hashes only. Made by tools/hdtex/make.py."]
    lines += [f"{key} {name}" for key, name in sorted(table[0].items())]
    (ROOT / "runtime/ge/hdtex_uces01245.inc").write_text("\n".join(lines + [')MAP"']) + "\n")


SQUARE16 = 0x0404  # the probe draws palettes 16x16


def write_table(words, pictures, work):
    """({our key: picture}, the probed palette hashes without their size)."""
    palettes = {p for p in pictures if p[16:] == "00000000"}
    by_high = {}
    for p in palettes:
        by_high.setdefault(int(p[8:12], 16), []).append((int(p[8:16], 16), p))
    table, used, bases, clash = {}, set(), set(), set()

    def add(key, picture):
        if table.setdefault(key, picture) != picture:
            clash.add(key)
        used.add(picture)

    for name, key, palette in zip(words[::3], words[1::3], words[2::3]):
        if palette == "1":
            base = int(name[8:16], 16) ^ SQUARE16
            bases.add(base)
            for middle, picture in by_high.get(base >> 16, ()):
                size = middle ^ base
                if size & 255 <= 9 and size >> 8 <= 9:
                    add(f"{key}-{1 << (size & 255)}x{1 << (size >> 8)}", picture)
        elif (picture := "00000000" + name[8:]) in pictures:
            add(key, picture)
    missing = sorted(pictures - used)
    (work / "missing.txt").write_text("".join(f"{p}\n" for p in missing))
    print(f"pack: {len(pictures)} pictures, {len(palettes)} by palette, {len(pictures) - len(palettes)} by data")
    print(f"found: {len(used & palettes)} by palette, {len(used - palettes)} by data; not found "
          f"{len(palettes - used)} and {len(pictures - palettes - used)}; table lines {len(table)}; "
          f"keys with two pictures: {len(clash)}")
    return table, bases


def check(dumps, bases):
    """PPSSPP's names from the running game must follow from the probe's."""
    good = bad = 0
    for folder in dumps:
        for file in Path(folder).glob("*.png"):
            if not re.fullmatch("[0-9a-f]{24}", file.stem) or int(file.stem[8:16], 16) <= 0xFFFF:
                continue
            width, height = struct.unpack(">II", file.read_bytes()[16:24])
            size = width.bit_length() - 1 | (height.bit_length() - 1) << 8
            if int(file.stem[8:16], 16) ^ size in bases:
                good += 1
            else:
                bad += 1
    if good or bad:
        print(f"self-test: {good} of {good + bad} captured palette names follow from the probe")


if __name__ == "__main__":
    main()
