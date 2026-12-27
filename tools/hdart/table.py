#!/usr/bin/env python3
"""Writes assets/hdart/table.tsv: which drawing replaces which picture of the game.

    table.py INVENTORY.tsv [ASSETS_DIR]

A picture's key is its size and a hash of its decoded pixels (tools/hdart/extract.cpp), so the same picture with
other colours has another key. INVENTORY is what inventory.py wrote: it says which picture has which name on the
disc. Only keys and names of drawings go into the table. Run it after adding a drawing; the build
(rust/hdart, hdart-pack) checks that every drawing named is there and can be drawn.

A drawing belongs to a picture by drawn/*.tsv (picture, drawing), by its own place (tunner_logo_M/ford.svg draws
piece_gt5m/tunner_logo_M/ford.img) or by same_as.tsv (picture name, drawing). A third column in drawn/*.tsv lists
the rectangles "x,y,width,height" the drawing covers; the rest of that picture stays the game's own.
"""
import csv
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def rows(path):
    for line in path.read_text(encoding="utf-8").splitlines():
        if line and not line.startswith("#"):
            yield line.split("\t")


def main():
    if len(sys.argv) not in (2, 3):
        raise SystemExit(__doc__)
    assets = Path(sys.argv[2]) if len(sys.argv) == 3 else ROOT / "assets/hdart"
    by_place, keys = {}, set()
    with open(sys.argv[1], encoding="utf-8", newline="") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            key = Path(row["png"]).stem
            keys.add(key)
            # The loader looks for a picture in a texture whose sides are the next powers of two.
            side = lambda n: 1 << (int(n) - 1).bit_length()  # noqa: E731
            expected = f"{side(row['width'])}x{side(row['height'])}-"
            wrong = [t for t in row["texture_keys"].split(";") if not t.startswith(expected)]
            if wrong:
                raise SystemExit(f"{key}: texture {wrong[0]} is not {expected[:-1]}")
            for place in row["disc_paths"].split("|"):
                by_place.setdefault(place.rsplit(".", 1)[0].removeprefix("piece_gt5m/"), set()).add(key)

    table, errors = {}, []

    def add(key, svg, why):
        if key not in keys:
            errors.append(f"{why}: no picture {key}")
        elif table.setdefault(key, svg) != svg:
            errors.append(f"{why}: {key} has two drawings, {table[key]} and {svg}")

    for tsv in sorted((assets / "drawn").glob("*.tsv")):
        if not tsv.stem.endswith("_skipped"):
            for row in rows(tsv):
                add(Path(row[0]).stem, "\t".join(row[1:]), tsv.name)
    for svg in sorted(assets.glob("*/*.svg")):
        if svg.parent.name != "letters":
            name = svg.relative_to(assets).with_suffix("").as_posix()
            if name not in by_place:
                errors.append(f"{name}.svg: no picture of this name on the disc")
            for key in by_place.get(name, ()):
                # The disc has some pictures twice under two names: their drawings are the same, the first serves both.
                add(key, table.get(key, name + ".svg"), name)
    for row in rows(assets / "same_as.tsv"):
        if not (assets / row[1]).exists():
            continue  # the large picture is not drawn yet
        for key in by_place.get(row[0], ()):
            add(key, row[1], "same_as.tsv")
    if errors:
        raise SystemExit("\n".join(errors))
    lines = ["# picture of the game (size, hash of its pixels)\tdrawing; made by tools/hdart/table.py"]
    lines += [f"{key}\t{svg}" for key, svg in sorted(table.items())]
    (assets / "table.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"{len(table)} pictures, {len(set(table.values()))} drawings")


if __name__ == "__main__":
    main()
