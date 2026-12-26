#!/usr/bin/env python3
"""Compare a redrawn picture (SVG or PNG) with the game's original texture (PNG).

Renders the SVG at the original's size and at 8 times (resvg, the installed binary or the crate in
cargo's cache, else rsvg-convert). Numbers compare premultiplied RGBA (transparent pixels' hidden
colour does not count, alpha does) against the SVG rendered at 8x and box-averaged down, because a
renderer's own antialiasing at 1x is coarser than the game's texels. Reports:
  - share of pixels off by more than 8, 16 and 48 of 255 in any premultiplied RGBA channel,
  - the largest channel error away from edges of the original,
  - PASS or FAIL against the thresholds given as options.
Writes a row picture: original enlarged 8x without smoothing, original enlarged 8x bilinear (as the
game's GE does), the redrawn picture at 8x, and the difference picture, with the numbers. Transparent
areas sit on a checkerboard.

Usage:
  compare.py INPUT.svg ORIGINAL.png [-o row.png] [options]
  compare.py --jobs jobs.tsv --sheet sheet.png [--rows DIR] [options]   # rows joined, each with a name
  compare.py --self-test

jobs.tsv: one job per line, TAB separated: name, input, original.

Options (defaults):
  --max-off8 0.02 --max-off16 0.005 --max-off48 0.0005   allowed share of pixels over each limit
  --max-away 16        largest allowed error (0..255) among pixels away from edges
  --edge-thresh 32     neighbour channel difference that makes an edge of the original
  --edge-radius 1      pixels around an edge that count as "at the edge"
  --scale 8            enlargement of the row picture
  --json               machine-readable result on stdout
Exit status: 0 when the comparison passes (or the self-test succeeds), 1 when it fails.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageFont

DEFAULTS = {"max_off8": 0.02, "max_off16": 0.005, "max_off48": 0.0005,
            "max_away": 16, "edge_thresh": 32, "edge_radius": 1, "scale": 8}
CHECK_A, CHECK_B = (204, 204, 204), (255, 255, 255)


def find_renderer():
    """(name, argv_builder) of the installed SVG renderer, or None."""
    for candidate in (shutil.which("resvg"), os.path.expanduser("~/.cargo/bin/resvg")):
        if candidate and os.access(candidate, os.X_OK):
            return "resvg " + subprocess.run([candidate, "--version"], capture_output=True, text=True).stdout.strip(), \
                lambda src, dst, w, h: [candidate, "-w", str(w), "-h", str(h), src, dst]
    rsvg = shutil.which("rsvg-convert")
    if rsvg:
        ver = subprocess.run([rsvg, "--version"], capture_output=True, text=True).stdout.strip()
        return "rsvg-convert " + ver, lambda src, dst, w, h: [rsvg, "-w", str(w), "-h", str(h), "-o", dst, src]
    return None


def is_svg(path):
    if str(path).lower().endswith(".svg"):
        return True
    with open(path, "rb") as f:
        head = f.read(256).lstrip()
    return head.startswith(b"<svg") or (head.startswith(b"<?xml") and b"<svg" in head)


def render_svg(renderer, src, dst, w, h):
    cmd = renderer[1](str(src), str(dst), w, h)
    subprocess.run(cmd, check=True, capture_output=True)
    img = Image.open(dst).convert("RGBA")
    if img.size != (w, h):
        raise SystemExit(f"renderer {renderer[0]} made {img.size}, wanted {(w, h)}")
    return img


def premul(img):
    """RGBA with colour multiplied by alpha (so hidden RGB under alpha 0 counts as zero)."""
    r, g, b, a = img.split()
    return Image.merge("RGBA", (ImageChops.multiply(r, a), ImageChops.multiply(g, a),
                                ImageChops.multiply(b, a), a))


def box_down_premul(big, scale):
    """Premultiplied RGBA of `big` averaged over scale x scale blocks (Pillow BOX)."""
    pm = premul(big)
    w, h = big.size[0] // scale, big.size[1] // scale
    ch = [c.resize((w, h), Image.BOX) for c in pm.split()]
    return Image.merge("RGBA", ch)


def edge_mask(w, h, px, thresh, radius):
    """Bytearray: 1 where a pixel has neighbours thresh apart, grown by radius (Chebyshev)."""
    mask = bytearray(w * h)
    row = w * 4

    def differs(i, j):
        return (abs(px[i] - px[j]) > thresh or abs(px[i + 1] - px[j + 1]) > thresh or
                abs(px[i + 2] - px[j + 2]) > thresh or abs(px[i + 3] - px[j + 3]) > thresh)

    for y in range(h):
        base = y * row
        for x in range(w):
            i = base + x * 4
            if x + 1 < w and differs(i, i + 4):
                mask[y * w + x] = 1
                mask[y * w + x + 1] = 1
            if y + 1 < h and differs(i, i + row):
                mask[y * w + x] = 1
                mask[(y + 1) * w + x] = 1
    for _ in range(radius):
        grown = bytearray(mask)
        for y in range(h):
            for x in range(w):
                if not mask[y * w + x]:
                    continue
                for dy in (-1, 0, 1):
                    yy = y + dy
                    if 0 <= yy < h:
                        for dx in (-1, 0, 1):
                            xx = x + dx
                            if 0 <= xx < w:
                                grown[yy * w + xx] = 1
        mask = grown
    return mask


def measure(a, b, opts, a_premul=False, b_premul=False):
    """Compare two same-size pictures in premultiplied RGBA. Returns numbers and the diff image.

    a_premul / b_premul say the picture is already premultiplied (the 8x render boxed down).
    """
    if a.size != b.size:
        raise ValueError(f"size differs: redrawn {a.size}, original {b.size}")
    w, h = a.size
    n = w * h
    ia = a if a_premul else premul(a)
    ib = b if b_premul else premul(b)
    pa, pb = ia.tobytes(), ib.tobytes()
    mask = edge_mask(w, h, pa, opts["edge_thresh"], opts["edge_radius"])
    off = [0, 0, 0]
    away_max, away_at = 0, None
    edges = 0
    for p in range(n):
        i = p * 4
        d = max(abs(pa[i] - pb[i]), abs(pa[i + 1] - pb[i + 1]),
                abs(pa[i + 2] - pb[i + 2]), abs(pa[i + 3] - pb[i + 3]))
        if d > 8:
            off[0] += 1
            if d > 16:
                off[1] += 1
                if d > 48:
                    off[2] += 1
        if mask[p]:
            edges += 1
        elif d > away_max:
            away_max, away_at = d, (p % w, p // w)
    res = {
        "width": w, "height": h, "pixels": n,
        "off8": off[0] / n, "off16": off[1] / n, "off48": off[2] / n,
        "away_max": away_max, "away_at": away_at, "edge_share": edges / n,
    }
    reasons = []
    for key in ("off8", "off16", "off48"):
        if res[key] > opts["max_" + key]:
            reasons.append(f"{key} {res[key]:.4%} > {opts['max_' + key]:.4%}")
    if away_max > opts["max_away"]:
        reasons.append(f"away {away_max} > {opts['max_away']}")
    res["pass"] = not reasons
    res["reasons"] = reasons
    res["diff"] = ImageChops.difference(ia, ib).convert("RGB")
    return res


def checker(size, cell=8):
    w, h = size
    img = Image.new("RGB", (w, h))
    px = img.load()
    for y in range(h):
        cy = (y // cell) & 1
        for x in range(w):
            px[x, y] = CHECK_B if (cy ^ ((x // cell) & 1)) else CHECK_A
    return img


def on_checker(rgba):
    bg = checker(rgba.size)
    bg.paste(rgba, mask=rgba.split()[3])
    return bg


def font(size=12):
    try:
        return ImageFont.load_default(size=size)
    except TypeError:
        return ImageFont.load_default()


def make_row(name, input_path, orig_path, opts, renderer):
    orig = Image.open(orig_path).convert("RGBA")
    w, h = orig.size
    scale = opts["scale"]
    with tempfile.TemporaryDirectory() as td:
        if is_svg(input_path):
            # Render at the original's size (checks the SVG at 1x) and at scale x.
            render_svg(renderer, input_path, Path(td) / "at.png", w, h)
            big = render_svg(renderer, input_path, Path(td) / "big.png", w * scale, h * scale)
            if scale > 1:
                red = box_down_premul(big, scale)
                red_premul = True
            else:
                red = big
                red_premul = False
            big_label = f"SVG {scale}x (rendered {w * scale}x{h * scale}" + \
                        (", boxed down for numbers)" if scale > 1 else ")")
        else:
            red = Image.open(input_path).convert("RGBA")
            red_premul = False
            big = red.resize((w * scale, h * scale), Image.NEAREST)
            big_label = f"PNG {scale}x (nearest)"
    res = measure(orig, red, opts, b_premul=red_premul)

    panels = [
        ("original %dx nearest" % scale, on_checker(orig.resize((w * scale, h * scale), Image.NEAREST))),
        ("original %dx bilinear (game)" % scale, on_checker(orig.resize((w * scale, h * scale), Image.BILINEAR))),
        (big_label, on_checker(big)),
        ("difference x4 (premultiplied)", diff_panel(res["diff"], scale)),
    ]
    pw, ph = w * scale, h * scale
    gap = 6
    cap = 20
    note_h = 52
    text = font(12)
    row_img = Image.new("RGB", (len(panels) * pw + (len(panels) - 1) * gap, cap + ph + note_h), (24, 24, 24))
    draw = ImageDraw.Draw(row_img)
    for k, (label, panel) in enumerate(panels):
        x = k * (pw + gap)
        draw.text((x + 4, 4), label, fill=(230, 230, 230), font=text)
        row_img.paste(panel, (x, cap))
    draw.text((4, cap + ph + 4),
              f"off >8: {res['off8']:.4%}   >16: {res['off16']:.4%}   >48: {res['off48']:.4%}",
              fill=(230, 230, 230), font=text)
    at = f" at {res['away_at']}" if res["away_at"] else ""
    draw.text((4, cap + ph + 19),
              f"largest error away from edges: {res['away_max']}{at}   edge pixels: {res['edge_share']:.2%}",
              fill=(230, 230, 230), font=text)
    verdict = "PASS" if res["pass"] else "FAIL: " + "; ".join(res["reasons"])
    draw.text((4, cap + ph + 34), verdict, fill=(120, 230, 120) if res["pass"] else (255, 110, 110), font=text)
    res.update({"name": name, "input": str(input_path), "original": str(orig_path),
                "row": row_img, "row_height": row_img.height})
    return res


def diff_panel(diff, scale):
    """Difference picture amplified x4, enlarged nearest, on black."""
    amp = diff.point(lambda v: min(255, v * 4))
    w, h = amp.size
    big = amp.resize((w * scale, h * scale), Image.NEAREST)
    return big


def build_sheet(rows, out_path):
    """Join row pictures vertically, each with its name on the left."""
    text = font(14)
    name_w = 0
    probe = ImageDraw.Draw(Image.new("RGB", (1, 1)))
    for r in rows:
        box = probe.textbbox((0, 0), r["name"], font=text)
        name_w = max(name_w, box[2] - box[0] + 16)
    width = name_w + max(r["row"].width for r in rows)
    height = sum(r["row"].height for r in rows) + 6 * (len(rows) - 1)
    sheet = Image.new("RGB", (width, height), (16, 16, 16))
    draw = ImageDraw.Draw(sheet)
    y = 0
    for r in rows:
        draw.text((8, y + r["row"].height // 2 - 8), r["name"], fill=(240, 240, 240), font=text)
        sheet.paste(r["row"], (name_w, y))
        y += r["row"].height + 6
    sheet.save(out_path)
    return sheet.size


def summarize(res, opts):
    return {k: res[k] for k in ("name", "width", "height", "off8", "off16", "off48",
                                "away_max", "away_at", "edge_share", "pass", "reasons")}


def run_one(args, input_path, orig_path, opts, renderer, out_path, name):
    res = make_row(name, input_path, orig_path, opts, renderer)
    res["renderer"] = renderer[0] if renderer else "none (PNG input)"
    res["row"].save(out_path)
    if args.json:
        print(json.dumps(summarize(res, opts)))
    else:
        print(f"{name}: {res['width']}x{res['height']}  off>8 {res['off8']:.4%}  "
              f"off>16 {res['off16']:.4%}  off>48 {res['off48']:.4%}  away {res['away_max']}"
              f"{' at ' + str(res['away_at']) if res['away_at'] else ''}  "
              f"{'PASS' if res['pass'] else 'FAIL: ' + '; '.join(res['reasons'])}")
    return res


def self_test(renderer):
    """A PNG passes against itself; shifted by one pixel fails; one colour changed by 24 fails."""
    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        base = Image.new("RGBA", (24, 24), (0, 0, 0, 0))
        d = ImageDraw.Draw(base)
        d.rectangle((4, 4, 19, 19), fill=(40, 90, 200, 255))
        d.rectangle((8, 8, 15, 15), fill=(230, 180, 60, 255))
        base.save(td / "base.png")
        same = base.copy()
        same.save(td / "same.png")
        shifted = Image.new("RGBA", base.size, (0, 0, 0, 0))
        shifted.paste(base, (1, 0))
        shifted.save(td / "shifted.png")
        changed = base.copy()
        px = changed.load()
        c = px[12, 12]
        px[12, 12] = (min(255, c[0] + 24), c[1], c[2], c[3])
        changed.save(td / "changed.png")

        opts = dict(DEFAULTS)
        a = measure(base, Image.open(td / "same.png").convert("RGBA"), opts)
        b = measure(base, Image.open(td / "shifted.png").convert("RGBA"), opts)
        c_res = measure(base, Image.open(td / "changed.png").convert("RGBA"), opts)
        # Hidden RGB under transparent pixels must not matter; alpha must.
        hidden = base.copy()
        hp = hidden.load()
        hp[0, 0] = (255, 255, 255, 0)
        hidden.save(td / "hidden.png")
        h_res = measure(base, Image.open(td / "hidden.png").convert("RGBA"), opts)
        checks_hidden = [("hidden RGB under alpha 0 passes", h_res["pass"])]
        checks = [("identical passes", a["pass"]),
                  ("shifted by one pixel fails", not b["pass"]),
                  ("one colour changed by 24 fails", not c_res["pass"])] + checks_hidden
        ok = all(v for _, v in checks)
        for label, v in checks:
            print(("ok   " if v else "FAIL ") + label)
        # SVG path through the renderer, same solid shapes on whole pixels.
        if renderer:
            svg = td / "base.svg"
            svg.write_text(
                '<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">'
                '<rect x="4" y="4" width="16" height="16" fill="#285ac8"/>'
                '<rect x="8" y="8" width="8" height="8" fill="#e6b43c"/></svg>')
            r = run_one(argparse.Namespace(json=False), svg, td / "base.png", opts, renderer,
                        td / "row.png", "selftest-svg")
            svg_ok = r["pass"]
            print(("ok   " if svg_ok else "FAIL ") + "SVG render of the base passes")
            ok = ok and svg_ok
        else:
            print("skip SVG self-test: no SVG renderer found")
        return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("input", nargs="?", help="SVG or PNG to compare")
    ap.add_argument("original", nargs="?", help="original texture PNG")
    ap.add_argument("-o", "--out", help="row picture to write (single mode)")
    ap.add_argument("--jobs", help="TSV: name, input, original (sheet mode)")
    ap.add_argument("--sheet", help="sheet picture joining the rows, with names")
    ap.add_argument("--rows", help="directory for the row pictures in sheet mode")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--max-off8", type=float, default=DEFAULTS["max_off8"])
    ap.add_argument("--max-off16", type=float, default=DEFAULTS["max_off16"])
    ap.add_argument("--max-off48", type=float, default=DEFAULTS["max_off48"])
    ap.add_argument("--max-away", type=int, default=DEFAULTS["max_away"])
    ap.add_argument("--edge-thresh", type=int, default=DEFAULTS["edge_thresh"])
    ap.add_argument("--edge-radius", type=int, default=DEFAULTS["edge_radius"])
    ap.add_argument("--scale", type=int, default=DEFAULTS["scale"])
    args = ap.parse_args()
    opts = {k: getattr(args, k) for k in DEFAULTS}
    renderer = find_renderer()

    if args.self_test:
        report_renderer(renderer)
        sys.exit(0 if self_test(renderer) else 1)

    if args.jobs:
        if not args.sheet:
            ap.error("--jobs needs --sheet")
        rows_dir = Path(args.rows) if args.rows else Path(args.sheet).with_suffix(".rows")
        rows_dir.mkdir(parents=True, exist_ok=True)
        results = []
        lines = [ln.rstrip("\n") for ln in open(args.jobs, encoding="utf-8") if ln.strip() and not ln.startswith("#")]
        if not lines:
            ap.error("no jobs in " + args.jobs)
        for ln in lines:
            name, input_path, orig_path = ln.split("\t")
            r = run_one(args, input_path, orig_path, opts, renderer,
                        rows_dir / (sanitize(name) + ".png"), name)
            results.append(r)
        size = build_sheet(results, args.sheet)
        if not args.json:
            print(f"sheet {args.sheet} {size[0]}x{size[1]}  {sum(r['pass'] for r in results)}/{len(results)} pass")
        sys.exit(0 if all(r["pass"] for r in results) else 1)

    if not args.input or not args.original:
        ap.error("give INPUT ORIGINAL, or --jobs with --sheet, or --self-test")
    if is_svg(args.input) and not renderer:
        raise SystemExit("no SVG renderer found (resvg or rsvg-convert)")
    report_renderer(renderer)
    out = Path(args.out) if args.out else Path(args.input).with_suffix(".compare.png")
    r = run_one(args, args.input, args.original, opts, renderer, out, Path(args.input).stem)
    if not args.json:
        print(f"row {out}  ({r['width'] * opts['scale']}x{r['height'] * opts['scale']} x4 panels)")
    sys.exit(0 if r["pass"] else 1)


def report_renderer(renderer):
    print("renderer: " + (renderer[0] if renderer else "none found (PNG input only)"), file=sys.stderr)


def sanitize(name):
    return "".join(c if c.isalnum() or c in "-_." else "_" for c in name) or "row"


if __name__ == "__main__":
    main()
