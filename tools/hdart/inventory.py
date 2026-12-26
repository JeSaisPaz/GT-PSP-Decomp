#!/usr/bin/env python3
"""Post-process the picture rows that hdart/extract.cpp decoded into the inventory tables.

Usage: inventory.py EXTRACT_DIR DUMP_ALL OUT_DIR VOLDIR

EXTRACT_DIR holds rows.tsv, files.tsv and orig/*.png from extract; VOLDIR is extracted/vol (for
GPB internal picture names in the containers' header tables).
DUMP_ALL is a folder of dumped textures (what a run saw or decoded; png keys and .clut palettes; it may be empty).
OUT_DIR gets:
  inventory.tsv             one row per unique picture (identical pictures joined)
  inventory_occurrences.tsv one row per picture occurrence (adds up to the decoded pictures)
  unreadable.tsv            picture containers with no decoded picture, with the reason
  larger.tsv                larger versions of the same picture found on the disc
  summary.txt               counts
Needs Pillow. No disc picture is written here; the PNGs stay in EXTRACT_DIR/orig.
"""
import math
import os
import struct
import sys
from collections import defaultdict
from pathlib import Path

from PIL import Image, ImageChops, ImageStat


def premul(img):
    r, g, b, a = img.split()
    return Image.merge("RGBA", (ImageChops.multiply(r, a), ImageChops.multiply(g, a),
                                ImageChops.multiply(b, a), a))


def mean_diff(a, b):
    """Mean absolute difference over the 4 channels of two same-size images (0..255)."""
    st = ImageStat.Stat(ImageChops.difference(a, b))
    return sum(st.mean) / 4.0


def find_larger(unique):
    """For each unique picture, larger pictures on the disc that look like a scaled copy of it."""
    items = []
    for key, meta in unique.items():
        img = Image.open(meta["png_path"]).convert("RGBA")
        w, h = img.size
        pm = premul(img)
        fp = Image.merge("RGBA", [c.resize((16, 16), Image.BOX) for c in pm.split()])
        items.append({"key": key, "w": w, "h": h, "area": w * h, "img": img, "pm": pm,
                      "fp": fp, "aspect": math.log(w / h)})
    buckets = defaultdict(list)
    for i, it in enumerate(items):
        buckets[round(it["aspect"] * 12)].append(i)
    found = {}
    for i, small in enumerate(items):
        b = round(small["aspect"] * 12)
        cand = set()
        for bb in (b - 1, b, b + 1):
            cand.update(buckets.get(bb, ()))
        hits = []
        for j in cand:
            if j == i:
                continue
            big = items[j]
            if big["area"] < small["area"] * 1.15 or big["w"] < small["w"] or big["h"] < small["h"]:
                continue
            if abs(big["aspect"] - small["aspect"]) > 0.05:
                continue
            # Tuned on the disc: a scaled copy (tuner_logo_S 100x76 vs _M 150x114) stays within ~2,
            # different pictures of the same shape/colours (course maps) are 15 and more apart.
            d16 = mean_diff(small["fp"], big["fp"])
            if d16 > 5.0:
                continue
            resized = Image.merge("RGBA", [c.resize((small["w"], small["h"]), Image.BOX)
                                           for c in big["pm"].split()])
            d = mean_diff(small["pm"], resized)
            if d <= 3.0:
                hits.append((d, big["key"], big["w"], big["h"]))
        if hits:
            hits.sort()
            found[small["key"]] = hits
    return found


def gpb_set_names(vol, rel):
    """GPB header (big-endian): count, table, names; each 16-byte table row has name offset and set offset."""
    path = vol / rel
    try:
        b = open(path, "rb").read()
    except OSError:
        return {}
    if b[:4] != b"3bpg" or len(b) < 0x20:
        return {}
    count, table = struct.unpack_from(">II", b, 0x0C)
    names = {}
    if table < 0x20 or table + count * 16 > len(b):
        return {}
    for i in range(count):
        no, so, _ln, _pad = struct.unpack_from(">4I", b, table + i * 16)
        if 0 < no < len(b) and so not in names:
            end = b.find(b"\0", no)
            s = b[no:end if end >= 0 else len(b)].decode("latin1")
            names[so] = s[:-4] if s.lower().endswith(".png") else s
    return names


def resolve_names(vol, rows):
    cache = {}
    out = []
    for r in rows:
        disc, name, set_i, tex_i, set_off = r[0], r[1], r[2], r[3], int(r[4])
        if disc not in cache:
            if disc.lower().endswith(".gpb"):
                cache[disc] = gpb_set_names(vol, disc)
            else:
                cache[disc] = {}
        gname = cache[disc].get(set_off)
        if gname:
            nm = gname if tex_i == "0" else f"{gname}.{tex_i}"
        elif disc.lower().endswith(".gpb"):
            nm = name
        else:
            nm = Path(disc).stem if tex_i == "0" else f"{Path(disc).stem}.{tex_i}"
        out.append(nm)
    return out


def main():
    if len(sys.argv) != 5:
        raise SystemExit(__doc__)
    ex, dump_all, out, vol = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4])
    out.mkdir(parents=True, exist_ok=True)
    rows = [l.rstrip("\n").split("\t") for l in open(ex / "rows.tsv", encoding="utf-8")][1:]
    files = [l.rstrip("\n").split("\t") for l in open(ex / "files.tsv", encoding="utf-8")][1:]
    rows = [r for r in rows if len(r) == 18]
    resolved = resolve_names(vol, rows)
    for r, nm in zip(rows, resolved):
        r[1] = nm
    # headers: disc name set tex set_offset png vis_w vis_h pow_w pow_h colors format swizzled key_vis key_pow pal_key pal_bytes error
    dump = Path(dump_all)
    pngs = {p.name[:-4] for p in dump.glob("*.png")} if dump.exists() else set()
    cluts = {p.name[:-5] for p in dump.glob("*.clut")} if dump.exists() else set()

    unique = {}
    occ_out = []
    drawn_pics = 0
    for r in rows:
        disc, name, set_i, tex_i, set_off, png, vw, vh, pw, ph, colors, fmt, swiz, key_vis, key_pow, pal_key, pal_bytes, err = r
        if err:
            occ_out.append(r + ["", "no"])
            continue
        drawn_png = key_pow in pngs
        pal_base = pal_key.rsplit("-", 2)[0] if pal_key else ""
        drawn_clut = bool(pal_base) and pal_base in cluts
        drawn = drawn_png or drawn_clut
        by = "png" if drawn_png and not drawn_clut else "clut" if drawn_clut and not drawn_png else "both" if drawn else "no"
        occ_out.append(r + [by, "yes" if drawn else "no"])
        u = unique.setdefault(key_vis, {
            "key_vis": key_vis, "png": png, "png_path": ex / "orig" / (png + ".png"),
            "w": int(vw), "h": int(vh), "colors": int(colors), "disc_paths": [], "names": [],
            "keys_pow": set(), "pal_keys": set(), "formats": set(), "count": 0,
            "drawn_png": False, "drawn_clut": False})
        if disc not in u["disc_paths"]:
            u["disc_paths"].append(disc)
        if name not in u["names"]:
            u["names"].append(name)
        if key_pow:
            u["keys_pow"].add(key_pow)
        if pal_key:
            u["pal_keys"].add(pal_key)
        u["formats"].add(int(fmt))
        u["count"] += 1
        u["drawn_png"] = u["drawn_png"] or drawn_png
        u["drawn_clut"] = u["drawn_clut"] or drawn_clut
        if drawn:
            drawn_pics += 1

    larger = find_larger(unique)
    with open(out / "inventory.tsv", "w", encoding="utf-8") as f:
        f.write("png\tsize\twidth\theight\tcolors\tloader_keys\ttexture_keys\tpalette_keys\t"
                "identical_pictures\tdisc_paths\tnames\tlarger_versions\tdrawn\tdrawn_by\tformats\n")
        for key, u in sorted(unique.items(), key=lambda kv: (-kv[1]["w"] * kv[1]["h"], kv[0])):
            loader = sorted(u["keys_pow"]) + sorted(u["pal_keys"])
            bigger = ";".join(f"{k}({w}x{h},diff={d:.1f})" for d, k, w, h in larger.get(key, []))
            by = "both" if u["drawn_png"] and u["drawn_clut"] else "png" if u["drawn_png"] else \
                 "clut" if u["drawn_clut"] else "no"
            f.write("\t".join([
                "orig/" + u["png"] + ".png", f'{u["w"]}x{u["h"]}', str(u["w"]), str(u["h"]),
                str(u["colors"]), ";".join(loader), ";".join(sorted(u["keys_pow"])),
                ";".join(sorted(u["pal_keys"])), str(u["count"]),
                "|".join(u["disc_paths"]), "|".join(u["names"]), bigger,
                "yes" if (u["drawn_png"] or u["drawn_clut"]) else "no", by,
                ";".join(str(x) for x in sorted(u["formats"]))]) + "\n")
    with open(out / "inventory_occurrences.tsv", "w", encoding="utf-8") as f:
        f.write("disc\tname\tset\ttex\tset_offset\tpng\tvis_w\tvis_h\tpow_w\tpow_h\tcolors\tformat\t"
                "swizzled\tkey_vis\tkey_pow\tpal_key\tpal_bytes\terror\tdrawn_by\tdrawn\n")
        for r in occ_out:
            f.write("\t".join(r) + "\n")
    unreadable = [f for f in files if f[3] == "picture" and not f[6].startswith("decoded")]
    with open(out / "unreadable.tsv", "w", encoding="utf-8") as f:
        f.write("disc\text\tbytes\tsets\tpictures\treason\n")
        for r in unreadable:
            f.write(f"{r[0]}\t{r[1]}\t{r[2]}\t{r[4]}\t{r[5]}\t{r[6]}\n")
    with open(out / "larger.tsv", "w", encoding="utf-8") as f:
        f.write("png\tsize\tlarger_key\tlarger_size\tdiff\n")
        for key, hits in sorted(larger.items()):
            u = unique[key]
            for d, big, w, h in hits:
                f.write(f"orig/{key}.png\t{u['w']}x{u['h']}\t{big}\t{w}x{h}\t{d:.1f}\n")
    total_files = len(files)
    picture_files = [f for f in files if f[3] == "picture"]
    decoded_files = [f for f in picture_files if f[6].startswith("decoded")]
    no_pic = [f for f in picture_files if f[6] == "no 3SXT picture inside"]
    other = [f for f in files if f[3] == "other"]
    pic_rows = sum(1 for r in rows if not r[17])
    summary = [
        f"files on disc in piece_gt5m/advertise/projects: {total_files}",
        f"  picture containers (img/txs/gpb): {len(picture_files)} (decoded {len(decoded_files)}, no picture {len(no_pic)}, unreadable {len(unreadable) - len(no_pic)})",
        f"  other files (bin/mpnt/rt2/adc/mproject): {len(other)}",
        f"pictures decoded: {pic_rows} occurrences, {len(unique)} unique pictures (identical ones joined)",
        f"unique pictures drawn by a game run: {sum(1 for u in unique.values() if u['drawn_png'] or u['drawn_clut'])} "
        f"(pictures with at least one occurrence drawn: {drawn_pics} occurrences)",
        f"unique pictures with a larger version on the disc: {len(larger)}",
    ]
    (out / "summary.txt").write_text("\n".join(summary) + "\n")
    print("\n".join(summary))


if __name__ == "__main__":
    main()
