#!/usr/bin/env python3
"""First grouping of the decoded originals by measured properties, and candidate lists.

Usage: classify.py INVENTORY_DIR OUT_DIR

INVENTORY_DIR holds inventory.tsv and orig/*.png (from hdart/inventory.py).
OUT_DIR gets:
  classify.tsv   every unique picture with its measurements and group
  groups.tsv     counts per group and measurement medians
  candidates.tsv 15 logos, 15 menu icons and buttons, 15 text candidates spread simple..hard
  classify.txt   the same counts in words
Groups (first pass, by measurement; course map by its piece_gt5m/course_map* source plus
measured drawing profile; glyph sheets by a font-like name or measured text-label profile):
  text       glyph sheets and text labels (16 colours, hard edges, no soft gradient, sparse ink, wide)
  course map maps of the tracks (course_map_menu, _S, _race, license_course_map_menu)
  photo      many colours and noise/gradient (soft and mid gradients large, dense colours, opaque)
  drawing    the rest: few flat colours and hard edges (icons, buttons, logos, panels, backgrounds)
Needs Pillow.
"""
import collections
import json
import math
import sys
from pathlib import Path

from PIL import Image, ImageChops


def premul(img):
    r, g, b, a = img.split()
    return Image.merge("RGBA", (ImageChops.multiply(r, a), ImageChops.multiply(g, a),
                                ImageChops.multiply(b, a), a))


def maxchan(d):
    r, g, b, a = d.split()
    return ImageChops.lighter(ImageChops.lighter(r, g), ImageChops.lighter(b, a))


def measure(path):
    im = Image.open(path).convert("RGBA")
    w, h = im.size
    n = w * h
    pm = premul(im)
    a = im.split()[3]
    cols = im.getcolors(n)
    colors = len(cols) if cols else n
    dom = max(c for c, _ in cols) / n if cols else 1.0
    ha = a.histogram()
    ink = 1.0 - ha[0] / n
    hist = [0] * 256
    total = 0
    if w > 1:
        d = maxchan(ImageChops.difference(pm.crop((1, 0, w, h)), pm.crop((0, 0, w - 1, h))))
        hh = d.histogram()
        for i, v in enumerate(hh):
            hist[i] += v
        total += (w - 1) * h
    if h > 1:
        d = maxchan(ImageChops.difference(pm.crop((0, 1, w, h)), pm.crop((0, 0, w, h - 1))))
        hh = d.histogram()
        for i, v in enumerate(hh):
            hist[i] += v
        total += w * (h - 1)
    total = total or 1
    flat = hist[0] / total
    soft = sum(hist[1:9]) / total
    mid = sum(hist[9:49]) / total
    hard = sum(hist[49:]) / total
    density = colors / (n * ink) if ink > 0 else 1.0
    return dict(w=w, h=h, n=n, colors=colors, ink=round(ink, 4), dom=round(dom, 4),
                flat=round(flat, 4), soft=round(soft, 4), mid=round(mid, 4), hard=round(hard, 4),
                density=round(density, 4))


def is_glyph_name(names):
    for n in names:
        nl = n.lower()
        if "/font/" in nl or nl.endswith("racefonts") or "racepositionfont" in nl or \
                nl.endswith("/racefonts") or nl.endswith("/racepositionfont"):
            return True
    return False


def classify(s, names, paths):
    if any("course_map" in p for p in paths) or any("course_map" in n for n in names):
        return "course_map"
    wide_text = (s["colors"] <= 32 and s["soft"] <= 0.03 and 8 <= s["h"] <= 64 and
                 s["w"] / s["h"] >= 2.0 and 0.05 < s["ink"] < 0.75 and s["hard"] >= 0.03)
    if is_glyph_name(names) or wide_text:
        return "text"
    photo = ((s["colors"] >= 1000) or
             (s["soft"] + s["mid"] >= 0.30 and (s["colors"] >= 64 or s["density"] >= 0.15)) or
             (s["density"] >= 0.35 and s["soft"] >= 0.08))
    return "photo" if photo else "drawing"


def complexity(s):
    c = 0.35 * min(1.0, s["colors"] / 256.0)
    c += 0.25 * min(1.0, (s["soft"] + s["mid"]) / 0.5)
    c += 0.20 * min(1.0, s["n"] / 100000.0)
    c += 0.20 * min(1.0, s["hard"] / 0.25)
    return round(c, 4)


def spread(rows, n):
    """Pick n rows evenly over complexity so simple and hard ones both appear."""
    rows = sorted(rows, key=lambda r: (r["complexity"], r["key"]))
    if len(rows) <= n:
        return rows
    out, used = [], set()
    for i in range(n):
        idx = round(i * (len(rows) - 1) / (n - 1))
        r = rows[idx]
        if r["key"] not in used:
            out.append(r)
            used.add(r["key"])
    j = 0
    while len(out) < n and j < len(rows):
        if rows[j]["key"] not in used:
            out.append(rows[j])
            used.add(rows[j]["key"])
        j += 1
    return sorted(out, key=lambda r: (r["complexity"], r["key"]))


def main():
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    inv_dir, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    inv = [l.rstrip("\n").split("\t") for l in open(inv_dir / "inventory.tsv", encoding="utf-8")][1:]
    # png,size,width,height,colors,loader_keys,texture_keys,palette_keys,identical_pictures,
    # disc_paths,names,larger_versions,drawn,drawn_by,formats
    pictures = []
    for r in inv:
        key = Path(r[0]).stem
        s = measure(inv_dir / r[0])
        names = r[10].split("|") if r[10] else []
        paths = r[9].split("|") if r[9] else []
        s["key"] = key
        s["png"] = r[0]
        s["names"] = names
        s["paths"] = paths
        s["drawn"] = r[12]
        s["colors_inv"] = int(r[4])
        s["group"] = classify(s, names, paths)
        s["complexity"] = complexity(s)
        pictures.append(s)

    with open(out / "classify.tsv", "w", encoding="utf-8") as f:
        f.write("key\tpng\tgroup\tsize\twidth\theight\tcolors\tink\tdom\tflat\tsoft\tmid\thard\t"
                "density\tcomplexity\tdrawn\tnames\tdisc_paths\n")
        for s in sorted(pictures, key=lambda s: (s["group"], s["complexity"], s["key"])):
            f.write("\t".join([
                s["key"], s["png"], s["group"], f'{s["w"]}x{s["h"]}', str(s["w"]), str(s["h"]),
                str(s["colors"]), f'{s["ink"]:.4f}', f'{s["dom"]:.4f}', f'{s["flat"]:.4f}',
                f'{s["soft"]:.4f}', f'{s["mid"]:.4f}', f'{s["hard"]:.4f}', f'{s["density"]:.4f}',
                f'{s["complexity"]:.4f}', s["drawn"], "|".join(s["names"]), "|".join(s["paths"])]) + "\n")

    groups = collections.defaultdict(list)
    for s in pictures:
        groups[s["group"]].append(s)
    with open(out / "groups.tsv", "w", encoding="utf-8") as f:
        f.write("group\tcount\tshare\tmedian_colors\tmedian_flat\tmedian_soft\tmedian_mid\t"
                "median_hard\tmedian_ink\tmedian_pixels\trule\n")
        rule = {
            "course_map": "source piece_gt5m/course_map* or license_course_map_menu (drawing profile: 16 colours, flat, hard edges)",
            "text": "glyph sheet name (font/RaceFonts/RacePositionFont) or measured: <=32 colours, soft<=0.03, 8<=h<=64, w/h>=2, 0.05<ink<0.75, hard>=0.03",
            "photo": "colours>=1000 or (soft+mid>=0.30 and (colours>=64 or density>=0.15)) or (density>=0.35 and soft>=0.08)",
            "drawing": "the rest: few flat colours, hard edges, low soft gradient",
        }
        for g in ("drawing", "photo", "text", "course_map"):
            arr = groups.get(g, [])
            if not arr:
                continue
            def med(k):
                v = sorted(x[k] for x in arr)
                return v[len(v) // 2]
            f.write(f"{g}\t{len(arr)}\t{len(arr) / len(pictures):.4f}\t{med('colors')}\t"
                    f"{med('flat'):.3f}\t{med('soft'):.4f}\t{med('mid'):.4f}\t{med('hard'):.4f}\t"
                    f"{med('ink'):.3f}\t{med('n')}\t{rule[g]}\n")

    # Candidate pools by name/source, picked over the complexity range.
    log_pool = [s for s in pictures if any("logo" in n.lower() for n in s["names"]) or
                any("logo" in p.lower() for p in s["paths"])]
    icon_pool = [s for s in pictures if any(
        ("/icon/" in n or "/button/" in n or "/component/psp/" in n or "/option/" in n)
        for n in s["names"])]
    text_pool = groups.get("text", [])
    glyphs = [s for s in text_pool if is_glyph_name(s["names"])]
    labels = [s for s in text_pool if s not in glyphs]
    picked = {
        "logo": spread(log_pool, 15),
        "menu icon and button": spread(icon_pool, 15),
        "text": sorted(glyphs + spread(labels, max(0, 15 - len(glyphs))), key=lambda s: (s["complexity"], s["key"])),
    }
    with open(out / "candidates.tsv", "w", encoding="utf-8") as f:
        f.write("category\tkey\tpng\tname\tsize\tgroup\tcolors\tink\tflat\tsoft\tmid\thard\t"
                "complexity\tdrawn\tdisc_path\tselected_because\n")
        for cat, rows in picked.items():
            for s in rows:
                if cat == "text":
                    why = "glyph sheet" if s in glyphs else "text label"
                elif cat == "logo":
                    why = "logo in name/source"
                else:
                    why = "icon/button/component in name"
                f.write("\t".join([
                    cat, s["key"], s["png"], s["names"][0] if s["names"] else "",
                    f'{s["w"]}x{s["h"]}', s["group"], str(s["colors"]), f'{s["ink"]:.3f}',
                    f'{s["flat"]:.3f}', f'{s["soft"]:.3f}', f'{s["mid"]:.3f}', f'{s["hard"]:.3f}',
                    f'{s["complexity"]:.3f}', s["drawn"], s["paths"][0] if s["paths"] else "", why]) + "\n")

    lines = ["groups (unique pictures, %d total):" % len(pictures)]
    for g in ("drawing", "photo", "text", "course_map"):
        arr = groups.get(g, [])
        lines.append(f"  {g}: {len(arr)}")
        lines.append(f"    rule: {rule[g]}")
    lines.append("candidate pools and picks:")
    for cat, pool, sel in (("logo", log_pool, picked["logo"]),
                           ("menu icon and button", icon_pool, picked["menu icon and button"]),
                           ("text", text_pool, picked["text"])):
        lines.append(f"  {cat}: pool {len(pool)}, picked {len(sel)}, complexity "
                     f"{sel[0]['complexity']:.2f}..{sel[-1]['complexity']:.2f}")
        for s in sel:
            nm = s["names"][0] if s["names"] else s["key"]
            lines.append(f"    {s['complexity']:.2f} {s['key']} {s['w']}x{s['h']} "
                         f"colours {s['colors']} {s['group']:9s} {nm}")
    (out / "classify.txt").write_text("\n".join(lines) + "\n")
    print("\n".join(lines[:12]))


if __name__ == "__main__":
    main()
