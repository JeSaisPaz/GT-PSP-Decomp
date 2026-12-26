#!/usr/bin/env python3
"""make_pgf.py must reproduce the committed fonts (runtime/fonts), give all digits one width, and the
runtime's PGF reader (runtime/hle/font) must read back what it wrote. Needs Pillow, resvg and g++."""
import csv
import subprocess
import tempfile
import unittest
from pathlib import Path

from PIL import __version__ as pillow, features

import make_pgf

RUNTIME = Path(__file__).resolve().parents[2] / "runtime"
# A letter, a digit, an accent, glyphs taller and wider than their box, a blank, a fallback-face sign.
TEXT = "A0é|W ■Ǆ"

READER = r"""
#include "hle/font/font.hpp"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
int main(int, char** argv) {
  std::ifstream file(argv[1], std::ios::binary);
  auto font = gt::hle::font::PgfFont::parse({std::istreambuf_iterator<char>(file), {}}, "test");
  if (!font) return 1;
  for (char** arg = argv + 2; *arg; ++arg) {
    const auto code = static_cast<uint16_t>(std::atoi(*arg));
    gt::hle::font::CharInfo info{};
    if (!font->get_char_info(code, 0, info)) return 2;
    std::printf("%u %u %d", info.width, info.height, info.data.h_shift);
    uint8_t buffer[64 * 64] = {};
    const gt::hle::font::GlyphImage image{gt::hle::font::kPixel8, 0, 0, 64, 64, 64, 0};
    if (info.width && !font->draw_glyph(code, 0, image, buffer, sizeof buffer)) return 3;
    for (uint32_t y = 0; y < info.height; ++y)
      for (uint32_t x = 0; x < info.width; ++x) std::printf(" %d", buffer[y * 64 + x] >> 4);
    std::printf("\n");
  }
}
"""


REQUESTS = r"""
#include "hle/font/font.hpp"
#include <cstdio>
#include <fstream>
#include <iterator>
int main(int, char** argv) {
  std::ifstream file(argv[1], std::ios::binary);
  auto font = gt::hle::font::PgfFont::parse({std::istreambuf_iterator<char>(file), {}}, "test");
  if (!font) return 1;
  std::printf("open");
  for (auto size : font->open_table_sizes()) std::printf(" %u", size);
  for (int code = 0; code < 0x10000; ++code)
    for (auto [data, picture] : font->glyph_buffer_sizes(static_cast<uint16_t>(code), 0, false))
      std::printf("\nU+%04X %u %u", code, data, picture);
  std::printf("\n");
}
"""


class Heap(unittest.TestCase):
    def test_latin_fonts_ask_for_the_memory_the_psps_ask_for(self):
        """One letter more or less moves the game's heap, and a recorded race then goes another way."""
        with open(make_pgf.HEAP, encoding="ascii", newline="") as f:
            rows = list(csv.DictReader(f, delimiter="\t"))
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "ask.cpp").write_text(REQUESTS)
            subprocess.run(["g++", "-std=c++20", f"-I{RUNTIME}", tmp / "ask.cpp", RUNTIME / "hle/font/font.cpp", "-o", tmp / "ask"], check=True)
            for name in (f"ltn{i}" for i in range(16)):
                got = subprocess.run([tmp / "ask", RUNTIME / f"fonts/{name}.pgf"], check=True, capture_output=True, text=True).stdout
                self.assertEqual(got.splitlines(), [f"{r['code']} {r[name]}" for r in rows if r[name]], name)


class Committed(unittest.TestCase):
    def test_the_generator_reproduces_them_byte_for_byte(self):
        with tempfile.TemporaryDirectory() as tmp:
            make_pgf.write_fonts(Path(tmp))
            made = {f.name: f.read_bytes() for f in Path(tmp).iterdir()}
        committed = {f.name: f.read_bytes() for f in (RUNTIME / "fonts").iterdir()}
        self.assertEqual(sorted(made), sorted(committed))
        differ = [name for name in made if made[name] != committed[name]]
        self.assertFalse(differ, f"committed with Pillow {make_pgf.PILLOW} and FreeType {make_pgf.FREETYPE}, "
                                 f"run here with {pillow} and {features.version('freetype2')}")


class OurLetters(unittest.TestCase):
    def test_every_letter_has_an_outline_of_its_size_or_is_blank(self):
        for name in ("ltn0", "ltn4", "jpn0"):
            letters = make_pgf.drawn_letters(name)  # fails on a missing outline or one of another size
            self.assertGreater(len(letters), 20, name)
            for char, (metrics, pixels) in letters.items():
                self.assertEqual(len(pixels), metrics["w"] * metrics["h"])
                self.assertEqual(any(pixels), not (char.isspace() or char == "\u00a0"), f"{name} {char!r}")
            files = {f.stem for f in (make_pgf.LETTERS / name).glob("*.svg")}
            self.assertEqual(files, {f"U+{ord(c):04X}" for c, (m, _) in letters.items() if m["w"]}, name)

    def test_a_glyph_table_never_rounds_their_widths(self):
        fixed = {(i, 7) for i in range(200)}
        rounded, table = make_pgf.advance_table([*fixed, *((1000 + i, 5) for i in range(200))], fixed)
        self.assertTrue(fixed <= set(table) and len(table) <= 255 and rounded[:200] == list(fixed))


class Digits(unittest.TestCase):
    def test_every_font_gives_all_digits_one_width(self):
        for name, spec in make_pgf.font_specs().items():
            face = make_pgf.Face(spec)
            widths = {face.glyph(digit)[0]["advance"] for digit in make_pgf.DIGITS}
            self.assertEqual(len(widths), 1, name)


class RoundTrip(unittest.TestCase):
    def test_runtime_reads_back_the_glyphs(self):
        specs = make_pgf.font_specs()
        spec = dict(specs["ltn0"], chars={c for c in TEXT})
        face = make_pgf.Face(spec)
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "font.pgf").write_bytes(make_pgf.build_pgf("ltn0", spec, face))
            (tmp / "read.cpp").write_text(READER)
            subprocess.run(["g++", "-std=c++20", f"-I{RUNTIME}", tmp / "read.cpp", RUNTIME / "hle/font/font.cpp", "-o", tmp / "read"], check=True)
            codes = [str(ord(c)) for c in TEXT]
            lines = subprocess.run([tmp / "read", tmp / "font.pgf", *codes], check=True, capture_output=True, text=True).stdout.splitlines()
        for char, line in zip(TEXT, lines, strict=True):
            metrics, pixels = face.glyph(char)
            width, height, advance, *drawn = map(int, line.split())
            self.assertEqual((width, height, advance, drawn), (metrics["w"], metrics["h"], metrics["advance"], pixels), char)
            self.assertLessEqual(width, spec["cell"][2], char)
            self.assertLessEqual(height, spec["cell"][3], char)


if __name__ == "__main__":
    unittest.main()
