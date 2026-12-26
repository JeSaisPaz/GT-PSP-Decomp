#!/usr/bin/env python3
"""Around letters.cpp: input pictures, metrics for the renderer, sheets to look at.

  letters.py pics FONTS FACE OUT.txt          glyph pictures and metrics of a face for letters.cpp
  letters.py metrics OUT.tsv FONTS:FONT ...   the fonts' metrics as numbers, one line per character
  letters.py words FONTS FACE SVGS OUT.png WORDS ...   original enlarged, as the game filters it, ours
  letters.py specimen FONTS FACE SVGS OUT.png [HEIGHT]  every character of the face

FONTS is a folder written by pgf_export (menu or symbols), FACE is regular, bold or symbols, SVGS a folder of
U+XXXX.svg.
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image

# The upright 18 px font that is drawn, and the slanted and 12 px ones that help to find its outlines.
FACES = {"regular": ("ltn0", "ltn2", "ltn8", "ltn10"), "bold": ("ltn4", "ltn6", "ltn12", "ltn14"), "symbols": ("jpn0",)}
SPACE = 8  # px; the game moves on by 0.4 of its line for a space and does not ask the font


def load(fonts):
    m = {}
    for line in open(Path(fonts) / "metrics.tsv", encoding="utf-8"):
        p = line.rstrip("\n").split("\t")
        if p[0] != "font":
            m[p[0], int(p[1][2:], 16)] = p
    return m


def alpha(fonts, p):
    return Image.open(Path(fonts) / p[3]).convert("RGBA").getchannel("A")


def pics(fonts, face, out):
    m = load(fonts)
    with open(out, "w", encoding="utf-8") as f:
        for i, font in enumerate(FACES[face]):
            for (name, code), p in m.items():
                if name != font or p[3] == "-":
                    continue
                w, h, x, y = map(int, p[4:8])
                dw, _, top, bottom, left = map(int, p[9:14])
                print(i, code, w, h, x, y, left, left + dw, top, bottom, p[17],
                      *(v // 17 for v in alpha(fonts, p).tobytes()), file=f)


def metrics(out, *sources):
    names = ("width height x y data_width data_height top bottom shift_x shift_y shift_vert_x shift_vert_y "
             "h_shift v_shift").split()
    with open(out, "w", encoding="utf-8") as f:
        print("font", "code_hex", *names, sep="\t", file=f)
        for source in sources:
            fonts, font = source.rsplit(":", 1)
            for (name, code), p in load(fonts).items():
                if name == font:
                    print(name, f"U+{code:04X}", *p[4:8], *p[9:19], sep="\t", file=f)


def outline(svgs, code):
    return re.search(r' d="([^"]*)"', (Path(svgs) / f"U+{code:04X}.svg").read_text()).group(1)


def resvg(svg):
    with tempfile.TemporaryDirectory() as td:
        a, b = Path(td) / "a.svg", Path(td) / "a.png"
        a.write_text(svg)
        subprocess.run(["resvg", str(a), str(b)], check=True)
        return Image.open(b).convert("RGB")


def words(fonts, face, svgs, out, *lines):
    m, k, rows = load(fonts), 10, []
    for s in lines:
        pen, items = 0, []
        for ch in s:
            p = m.get((FACES[face][0], ord(ch)))
            if ch == " " or p is None:
                pen += SPACE * 64
                continue
            items.append((ord(ch), pen // 64, p))
            pen += int(p[17])
        w, top = pen // 64 + 4, 20
        pic, paths = Image.new("L", (w, 26)), []
        for code, x, p in items:
            a = alpha(fonts, p)
            pic.paste(255, (x + int(p[6]) + 2, top - int(p[7])), a)
            paths.append(f'<path transform="translate({(x + 2) * 64} 0)" d="{outline(svgs, code)}"/>')
        svg = resvg(f'<svg xmlns="http://www.w3.org/2000/svg" width="{w * k}" height="{26 * k}" '
                    f'viewBox="0 {-top * 64} {w * 64} {26 * 64}" fill="#fff"><rect y="{-top * 64}" width="{w * 64}" '
                    f'height="{26 * 64}" fill="#000"/>{"".join(paths)}</svg>')
        for how in (Image.NEAREST, Image.BILINEAR):
            rows.append(pic.resize((w * k, 26 * k), how).convert("RGB"))
        rows.append(svg)
    img = Image.new("RGB", (max(r.width for r in rows), sum(r.height + 2 for r in rows)), (90, 90, 90))
    y = 0
    for r in rows:
        img.paste(r, (0, y))
        y += r.height + 2
    img.save(out)


def specimen(fonts, face, svgs, out, height=90):
    m, k, x, y, paths = load(fonts), int(height) / 900, 100, 1300, []
    for (font, code), p in m.items():
        if font != FACES[face][0] or p[3] == "-":
            continue
        if x + int(p[17]) > 20000:
            x, y = 100, y + 1700
        paths.append(f'<path transform="translate({x} {y})" d="{outline(svgs, code)}"/>')
        x += int(p[17]) + 150
    y += 500
    resvg(f'<svg xmlns="http://www.w3.org/2000/svg" width="{round(20100 * k)}" height="{round(y * k)}" '
          f'viewBox="0 0 20100 {y}"><rect width="20100" height="{y}" fill="#fff"/>{"".join(paths)}</svg>').save(out)


if __name__ == "__main__":
    if len(sys.argv) < 4 or sys.argv[1] not in ("pics", "metrics", "words", "specimen"):
        sys.exit(__doc__)
    globals()[sys.argv[1]](*sys.argv[2:])
