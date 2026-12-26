#!/usr/bin/env python3
"""Makes the 18 PGF fonts the game's text is drawn with, from the letters in assets/hdart/letters and, where there
are none, the free fonts in tools/fonts/src.

    make_pgf.py OUT_DIR        the 18 .pgf files and the fonts' licences
    make_pgf.py runtime/fonts  the committed copies, which the game uses (test_make_pgf.py checks them)

The game asks sceLibFont for the PSP's system fonts by their place in the firmware's list
(runtime/hle/font/font.cpp), so every file of that list is made, under its name. No byte of the
PSP fonts is used: sizes and horizontal scales below are plain numbers chosen so that capitals are
as tall as the PSP's and the game's strings (English and French) are about as wide as with them
(99th percentile of the width ratio within 5%).
The menu fonts ltn0 and ltn4 and the symbols of jpn0 are redrawn (assets/hdart/letters, outlines of our own; in its
metrics.tsv the widths and offsets the PSP's fonts have, plain numbers): with them the game's text is as wide and
stands where it does on the PSP, and the renderer draws the same outlines at screen size.
Needs Pillow and the program resvg 0.45.1; the committed files are reproduced byte for byte with PILLOW and FREETYPE
below.
"""
import argparse
import csv
import shutil
import struct
import subprocess
import sys
import tempfile
import unicodedata
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

SRC = Path(__file__).resolve().parent / "src"
LETTERS = Path(__file__).resolve().parents[2] / "assets/hdart/letters"
PILLOW, FREETYPE = "13.0.0", "2.14.3"
# What the PSP's fonts ask the game's memory for, in bytes: when one is opened, and for each letter its data and its
# picture. The game's heap, and with it a recorded race, takes another course when a font asks for other sizes.
HEAP = Path(__file__).resolve().parent / "heap.tsv"
DIGITS = "0123456789"
SANS, SANS_ITALIC = "Rubik[wght].ttf", "Rubik-Italic[wght].ttf"
SERIF, SERIF_ITALIC = "SourceSerif4[opsz,wght].ttf", "SourceSerif4-Italic[opsz,wght].ttf"
# Has Japanese, and every symbol of the game's texts that the others lack.
JAPANESE = "MPLUS1p-Regular.ttf"

# Text size 10.125pt (ltn8..15: 7pt) at 128 dpi, which the font info reports.
LARGE, SMALL = 10.125, 7.0

# (file, source, weight, em in pixels, horizontal scale)
_STYLES = [
    ("ltn0", SANS, 400, 20.0, 1.03),
    ("ltn1", SERIF, 400, 19.96, 0.98),
    ("ltn2", SANS_ITALIC, 400, 20.0, 1.035),
    ("ltn3", SERIF_ITALIC, 400, 19.43, 1.05),
    ("ltn4", SANS, 800, 20.25, 0.97),
    ("ltn5", SERIF, 700, 20.41, 0.98),
    ("ltn6", SANS_ITALIC, 800, 20.25, 0.97),
    ("ltn7", SERIF_ITALIC, 700, 19.98, 0.99),
]
_SMALL_EM = 13.35 / 20.0  # ltn8..15 are ltn0..7, small

# The box each PSP font gives a glyph, in pixels to the quarter. The game sizes its glyph cache and
# scales its text by these, so a font with another box changes the size of all text.
# (max width, max height, bitmap width, bitmap height, max advance, base y, ascender, descender,
#  line advance, left x, centre x, top y)
CELLS = {
    "jpn0": (18.25, 19.5, 19, 20, 18.75, 18.75, 15.75, -2.25, 18.0, 15.75, -9.0, 18.0),
    "ltn0": (22.75, 19.0, 23, 20, 24.75, 18.75, 13.5, -3.0, 17.0, 3.0, -11.25, 0.25),
    "ltn1": (22.75, 18.25, 23, 20, 24.75, 18.0, 13.5, -3.0, 17.0, 3.25, -11.25, 0.25),
    "ltn2": (24.0, 19.0, 25, 20, 24.75, 18.75, 13.5, -3.0, 17.0, 5.5, -12.0, 0.25),
    "ltn3": (24.0, 18.25, 25, 20, 24.75, 18.0, 13.5, -3.0, 17.0, 4.75, -12.0, 0.25),
    "ltn4": (23.5, 20.25, 24, 21, 25.5, 19.75, 13.5, -3.0, 17.0, 3.0, -11.75, 0.25),
    "ltn5": (23.5, 19.0, 24, 20, 25.5, 18.5, 13.5, -3.0, 17.0, 3.25, -11.75, 0.25),
    "ltn6": (25.25, 20.25, 27, 21, 25.5, 19.75, 13.5, -3.0, 17.0, 5.25, -12.75, 0.25),
    "ltn7": (25.25, 19.0, 27, 20, 25.5, 18.5, 13.5, -3.0, 17.0, 4.25, -12.75, 0.25),
    "ltn8": (15.25, 12.75, 16, 14, 16.5, 12.5, 9.0, -2.0, 11.5, 2.0, -7.5, 0.25),
    "ltn9": (15.25, 12.25, 16, 14, 16.5, 12.0, 9.0, -2.0, 11.5, 2.25, -7.5, 0.25),
    "ltn10": (16.0, 12.75, 17, 14, 16.5, 12.5, 9.0, -2.0, 11.5, 3.75, -8.0, 0.25),
    "ltn11": (16.0, 12.25, 17, 14, 16.5, 12.0, 9.0, -2.0, 11.5, 3.25, -8.0, 0.25),
    "ltn12": (15.75, 13.5, 17, 15, 17.0, 13.25, 9.0, -2.0, 11.5, 2.0, -7.75, 0.25),
    "ltn13": (15.75, 12.5, 17, 14, 17.0, 12.25, 9.0, -2.0, 11.5, 2.25, -7.75, 0.25),
    "ltn14": (17.0, 13.5, 18, 15, 17.0, 13.25, 9.0, -2.0, 11.5, 3.5, -8.5, 0.25),
    "ltn15": (17.0, 12.5, 18, 14, 17.0, 12.25, 9.0, -2.0, 11.5, 3.0, -8.5, 0.25),
    "kr0": (19.5, 18.5, 21, 20, 19.5, 15.25, 15.5, -4.0, 21.25, 14.25, -9.75, 1.0),
}

SUPERSAMPLE = 8


def latin_characters():
    """The Western and Cyrillic Windows code pages, combining marks and a few signs."""
    chars = {chr(c) for c in range(0x20, 0x7F)} | {chr(c) for c in range(0xA0, 0x100)}
    for page in ("cp1252", "cp1251"):
        chars |= {bytes([i]).decode(page, "ignore") for i in range(0x80, 0x100)} - {""}
    chars |= set("\u0301\u0306\u0308\u04c0") | set("\u0338\u2206\u2219\u221a\u221e\u2248\u2260\u2264\u2265")
    # As many as the PSP's Latin fonts have, which lack these two: the game asks for memory for every character there is.
    return {c for c in chars if unicodedata.category(c) != "Cc"} - set("\u017d\u017e")


def japanese_characters():
    """Latin, the JIS X 0208 set (kana, kanji, full-width forms) and the signs the disc's texts use."""
    chars = latin_characters()
    for lead in range(0xA1, 0xFF):
        for trail in range(0xA1, 0xFF):
            chars |= set(bytes([lead, trail]).decode("euc_jp", "ignore"))
    chars |= set("\u2011\u2160\u2161\u2162\u2163\u2164\u2192\u24b8\u24c5\u24c7\u25a0\u25a1\u25b3\u25cf\u2605\u2606\u30fb\u30fc\uff08\uff09\uff65\uffe1\uff5e\uff0d")
    return chars


def font_specs():
    """file name -> everything needed to draw it."""
    specs = {}
    for index, (name, source, weight, em, scale) in enumerate(_STYLES):
        specs[name] = dict(source=source, weight=weight, em=em, scale=scale, size=LARGE)
        specs[f"ltn{index + 8}"] = dict(source=source, weight=weight, em=em * _SMALL_EM, scale=scale, size=SMALL)
    latin = latin_characters()
    for spec in specs.values():
        spec["chars"] = latin
    specs["jpn0"] = dict(specs["ltn0"], chars=japanese_characters())
    # The EU disc has no Korean text; the game still opens this place in the list.
    specs["kr0"] = dict(specs["ltn0"])
    for name in ("ltn0", "ltn4", "jpn0"):
        specs[name]["letters"] = name
    for name, spec in specs.items():
        spec["cell"] = CELLS[name]
    return specs


class Source:
    """A TrueType face at one size and weight, able to tell which characters it has."""

    def __init__(self, file, size, weight=None):
        # The basic layout, so that the result does not depend on whether libraqm is installed.
        self.font = ImageFont.truetype(str(SRC / file), size, layout_engine=ImageFont.Layout.BASIC)
        if weight is not None and "[" in file:
            axes = self.font.get_variation_axes()
            self.font.set_variation_by_axes([weight if a["name"] == b"Weight" else a["default"] for a in axes])
        self.missing = self._shape("\U0010fffd")

    def _shape(self, char):
        mask = self.font.getmask(char)
        return mask.size, bytes(mask)

    def has(self, char):
        return char.isspace() or self._shape(char) != self.missing


def drawn_letters(name):
    """char -> (metrics, 4-bit pixels) of our own outlines for this font."""
    letters = {}
    with open(LETTERS / "metrics.tsv", encoding="utf-8", newline="") as f:
        rows = [r for r in csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE) if r["font"] == name]
    with tempfile.TemporaryDirectory() as tmp:
        for row in rows:
            v = {key: int(value) for key, value in row.items() if key not in ("font", "code_hex")}
            w, h, pixels = v["width"], v["height"], []
            if w and h:
                picture = Path(tmp) / "letter.png"
                svg = LETTERS / name / f"{row['code_hex']}.svg"
                subprocess.run(["resvg", "--zoom", "16", svg, picture], check=True)
                with Image.open(picture) as drawn:
                    assert drawn.size == (w * 16, h * 16), svg
                    coverage = drawn.getchannel("A").reduce(16).tobytes()
                # The PSP's fonts round like this: half a level up, and the highest level is a full pixel.
                pixels = [min(15, (a * 16 + 127) // 255) for a in coverage]
            letters[chr(int(row["code_hex"][2:], 16))] = dict(
                dim=(v["data_width"], v["data_height"]),
                bearing=(v["shift_x"], v["shift_y"]),
                vertical=(v["shift_vert_x"], v["shift_vert_y"]),
                advance=v["h_shift"],
                line=v["v_shift"],
                w=w,
                h=h,
                left=v["x"],
                top=v["y"],
            ), pixels
    return letters


class Face:
    """The glyphs of one PGF file: our outlines, then the chosen face, then the Japanese one for what it lacks."""

    def __init__(self, spec):
        self.drawn = drawn_letters(spec["letters"]) if "letters" in spec else {}
        main = (spec["source"], spec["weight"], spec["em"], spec["scale"])
        # Japanese is drawn at the PSP's full width: one em of 18 pixels.
        fallback = (JAPANESE, None, 18.0 * spec["size"] / LARGE, 1.0)
        self.box = spec["cell"][2:4]
        self.parts = []
        for file, weight, em, scale in (main, fallback):
            self.parts.append((Source(file, round(em * SUPERSAMPLE), weight), scale))

    def glyph(self, char):
        """(metrics, 4-bit pixels) or None. Metrics are 26.6: width, height, bearing x, bearing y,
        advance; then the bitmap's size and integer position."""
        if char in self.drawn:
            return self.drawn[char]
        for source, scale in self.parts:
            if source.has(char):
                break
        else:
            if char != "\u04c0":
                return None
            return dict(dim=(0, 0), bearing=(0, 0), advance=0, w=0, h=0, left=0, top=0), []  # blank in the PSP's too
        font, k = source.font, scale / SUPERSAMPLE
        own = font.getlength(char) * k
        # Like the PSP's fonts, all digits take the same room, so that times do not shift as they
        # change; each one sits in the middle of the widest's.
        room = max(map(font.getlength, DIGITS)) * k if char in DIGITS else own
        advance, pad = round(room * 64), (room - own) / 2
        x0, y0, x1, y1 = font.getbbox(char, anchor="ls")
        if x1 <= x0 or y1 <= y0 or char.isspace():
            return dict(dim=(0, 0), bearing=(0, 0), advance=advance, w=0, h=0, left=0, top=0), []
        bearing_x, bearing_y = x0 * k + pad, -y0 / SUPERSAMPLE
        width, height = (x1 - x0) * k, (y1 - y0) / SUPERSAMPLE
        left, top = int(bearing_x // 1), int(-(-bearing_y // 1))
        w = max(1, int(-(-(bearing_x + width) // 1)) - left)
        h = max(1, top - int((bearing_y - height) // 1))
        # The few glyphs larger than the box (tall accents, wide signs) are pressed into it.
        press_x, press_y = max(1.0, w / self.box[0]), max(1.0, h / self.box[1])
        out_w, out_h = min(w, self.box[0]), min(h, self.box[1])
        # Draw unscaled at SUPERSAMPLE, then average down: that also applies the horizontal scale.
        canvas = Image.new("L", (round(w / scale * SUPERSAMPLE), h * SUPERSAMPLE))
        origin = ((pad - left) / scale * SUPERSAMPLE, top * SUPERSAMPLE)
        ImageDraw.Draw(canvas).text(origin, char, font=font, fill=255, anchor="ls")
        pixels = [(v * 15 + 127) // 255 for v in canvas.resize((out_w, out_h), Image.BOX).tobytes()]
        metrics = dict(
            dim=(round(width / press_x * 64), round(height / press_y * 64)),
            bearing=(round(bearing_x / press_x * 64), round(bearing_y / press_y * 64)),
            advance=advance,
            w=out_w,
            h=out_h,
            left=int(bearing_x / press_x // 1),
            top=int(-(-bearing_y / press_y // 1)),
        )
        return metrics, pixels


# ---------------------------------------------------------------------------
# PGF. The layout is that of runtime/hle/font/font.cpp: header, metric tables, character map,
# glyph pointers, glyph records. All bit fields are least significant bit first.


class Bits:
    def __init__(self):
        self.value, self.length = 0, 0

    def put(self, value, width):
        self.value |= (value & ((1 << width) - 1)) << self.length
        self.length += width

    def bytes(self, unit=4):
        size = (self.length + 7) // 8
        return self.value.to_bytes((size + unit - 1) // unit * unit, "little")


def pack(values, width):
    # One big integer built from bytes is linear; shifting into it would not be.
    text = "".join(format(v, f"0{width}b") for v in reversed(values))
    size = (len(text) + 31) // 32 * 4
    return int(text or "0", 2).to_bytes(size, "little")


def run_length(pixels):
    """Nibble RLE: control 0..7 repeats the next value control+1 times; 8..15 is 16-control literals."""
    nibbles, at = [], 0
    while at < len(pixels):
        run = 1
        while run < 8 and at + run < len(pixels) and pixels[at + run] == pixels[at]:
            run += 1
        if run > 1:
            nibbles += [run - 1, pixels[at]]
            at += run
            continue
        end = at + 1
        while end - at < 8 and end < len(pixels) and (end + 1 >= len(pixels) or pixels[end] != pixels[end + 1]):
            end += 1
        nibbles += [16 - (end - at), *pixels[at:end]]
        at = end
    nibbles += [0] * (len(nibbles) % 2)
    return bytes(low | high << 4 for low, high in zip(nibbles[::2], nibbles[1::2]))


def table_of(pairs, limit=255):
    """The most frequent pairs, at most `limit` (index 255 means a zero pair)."""
    counts = {}
    for pair in pairs:
        counts[pair] = counts.get(pair, 0) + 1
    return sorted(sorted(counts, key=lambda p: -counts[p])[:limit])


def advance_table(advances, fixed):
    """Advances (width, line) must be indexed: rounds the widths outside `fixed` coarser until at most 255 different
    pairs are left."""
    step = 1
    while True:
        rounded = [a if a in fixed else (round(a[0] / step) * step, a[1]) for a in advances]
        if len(set(rounded)) <= 255:
            return rounded, sorted(set(rounded))
        step *= 2


def build_pgf(name, spec, face=None):
    """The bytes of one PGF file."""
    face = face or Face(spec)
    codes, glyphs = [], []
    for char in sorted(spec["chars"] | set(face.drawn)):
        glyph = face.glyph(char) if ord(char) <= 0xFFFF else None
        if glyph:
            codes.append(ord(char))
            glyphs.append(glyph)

    max_w, max_h, box_w, box_h, max_advance, base_y, ascender, descender, line, left_x, centre_x, top_y = spec["cell"]
    ascender, line = round(ascender * 64), round(line * 64)
    advances, adv_values = advance_table([(m["advance"], m.get("line", line)) for m, _ in glyphs],
                                         {(m["advance"], m["line"]) for m, _ in glyphs if "line" in m})
    pairs = {
        "dim": [m["dim"] for m, _ in glyphs],
        # Horizontal bearing and vertical-layout x; bearing above the baseline and vertical-layout y.
        "x": [(m["bearing"][0], m["vertical"][0] if "vertical" in m else -m["dim"][0] // 2) for m, _ in glyphs],
        "y": [(m["bearing"][1], m["vertical"][1] if "vertical" in m else ascender - m["bearing"][1] if m["h"] else ascender)
              for m, _ in glyphs],
    }
    tables = {key: table_of(values) for key, values in pairs.items()}
    index = {key: {pair: i for i, pair in enumerate(values)} for key, values in tables.items()}
    adv_index = {a: i for i, a in enumerate(adv_values)}

    with open(HEAP, encoding="ascii", newline="") as f:
        asked = {row["code"]: row[name] for row in csv.DictReader(f, delimiter="\t")}
    records, pointers, heap = bytearray(), [], []
    for i, (metrics, pixels) in enumerate(glyphs):
        body = bytearray()
        indexed = []
        for key in ("dim", "x", "y"):
            pair = pairs[key][i]
            if pair in index[key]:
                body.append(index[key][pair])
                indexed.append(1)
            else:
                body += struct.pack("<ii", *pair)
                indexed.append(0)
        body.append(adv_index[advances[i]])
        body += run_length(pixels)
        length = 8 + len(body)
        heap += map(int, asked.get(f"U+{codes[i]:04X}", "").split() or (len(body), metrics["w"] * metrics["h"]))
        assert length < 1 << 14 and metrics["w"] < 128 and metrics["h"] < 128, f"glyph too large: U+{codes[i]:04X}"
        head = Bits()
        head.put(length, 14)
        head.put(metrics["w"], 7)
        head.put(metrics["h"], 7)
        head.put(metrics["left"], 7)
        head.put(metrics["top"], 7)
        head.put(1, 2)  # rows
        for flag in indexed:
            head.put(flag, 1)
        head.put(1, 1)  # advance
        head.put(0, 16)  # no shadow
        pointers.append(len(records) // 4)
        records += head.bytes(8) + body
        records += bytes(-len(records) % 4)

    first, last = codes[0], codes[-1]
    map_bits = len(codes).bit_length()
    charmap = [(1 << map_bits) - 1] * (last - first + 1)
    for gid, code in enumerate(codes):
        charmap[code - first] = gid
    pointer_bits = max(1, max(pointers).bit_length())

    header = bytearray(392)

    def put(offset, fmt, *values):
        struct.pack_into("<" + fmt, header, offset, *values)

    put(0x02, "H", len(header))
    header[0x04:0x08] = b"PGF0"
    put(0x08, "ii", 2, 6)  # revision, version
    put(0x10, "iiii", len(charmap), len(codes), map_bits, pointer_bits)
    header[0x20:0x23] = bytes([4, 4, 4])  # map and pointer rounding, bits per pixel
    size = round(spec["size"] * 64)
    put(0x24, "iiii", size, size, 128 * 64, 128 * 64)
    title = f"GT Beyond {name} ({spec['source'].split('[')[0]})".encode()[:63]
    header[0x35 : 0x35 + len(title)] = title
    header[0x75:0x7C] = b"Regular"
    put(0xB6, "HH", first, last)
    # ascender, descender, left x, base y, centre x, top y, advance h and v, width, height
    fixed = (round(v * 64) for v in (descender, left_x, base_y, centre_x, top_y, max_advance))
    put(0xD4, "8i", ascender, *fixed, line)
    put(0xF4, "ii", round(max_w * 64), round(max_h * 64))
    put(0xFC, "HH", box_w, box_h)
    put(0x100, "H", 4)  # a glyph pointer counts 4-byte units
    header[0x102:0x106] = bytes([len(tables["dim"]), len(tables["x"]), len(tables["y"]), len(adv_values)])

    out = bytearray(header)
    for key in ("dim", "x", "y"):
        for pair in tables[key]:
            out += struct.pack("<ii", *pair)
    for pair in adv_values:
        out += struct.pack("<ii", *pair)
    out += pack(charmap, map_bits)
    out += pack(pointers, pointer_bits)
    out += records
    out += b"HEAP" + struct.pack(f"<9I{len(heap)}H", *map(int, asked["open"].split()), *heap)
    return bytes(out)


def write_fonts(out):
    out.mkdir(parents=True, exist_ok=True)
    done, specs = {}, font_specs()
    for name, spec in specs.items():
        key = tuple(sorted((k, tuple(sorted(v)) if k == "chars" else v) for k, v in spec.items()))
        data = done.get(key) or build_pgf(name, spec)
        done[key] = data
        (out / f"{name}.pgf").write_bytes(data)
    # The fonts stay under the OFL: their folder is shipped with the licences.
    for licence in SRC.glob("OFL-*.txt"):
        shutil.copyfile(licence, out / licence.name)
    return len(specs)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("out", type=Path)
    args = parser.parse_args()
    print(f"wrote {write_fonts(args.out)} fonts to {args.out}")


if __name__ == "__main__":
    sys.exit(main())
