"""Made-up pictures only: nothing here needs the disc."""
import sys
import tempfile
import unittest
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import join  # noqa: E402
import measure  # noqa: E402


def noisy(h, w, colour=(96, 110, 60), spread=18, seed=1):
    """A repeating patch of ground as the game has them: few colours, soft patches."""
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[0:h, 0:w]
    soft = np.sin(2 * np.pi * x / w) * np.cos(2 * np.pi * y / h) * spread
    out = np.empty((h, w, 4), np.uint8)
    for c in range(3):
        out[..., c] = np.clip(np.round((colour[c] + soft + rng.normal(0, 4, (h, w))) / 8) * 8, 0, 255)
    out[..., 3] = 255
    return out


def material(size=1024, seed=2):
    rng = np.random.default_rng(seed)
    grey = join.blur(rng.normal(128, 90, (size, size, 1)), 1.2, 'xy')
    return np.dstack([np.clip(np.repeat(grey, 3, 2), 0, 255), np.full((size, size), 255)]).astype(np.uint8)


def leaves(size=1024, seed=3):
    out = material(size, seed)
    out[..., 3] = np.where(join.blur(np.random.default_rng(seed).normal(0, 1, (size, size, 1)), 3, 'xy')[..., 0] > -0.05, 255, 0)
    return out


SVG = ('<svg xmlns="http://www.w3.org/2000/svg" width="64" height="32"><rect width="64" height="32" fill="#eee"/>'
       '<circle cx="20" cy="16" r="10" fill="#c00"/></svg>')


class Join(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory()
        self.addCleanup(self.folder.cleanup)
        self.svg = Path(self.folder.name) / 'sign.svg'
        self.svg.write_text(SVG)
        self.library = {'ground': (material(), 256.0), 'leaves': (leaves(), 256.0)}

    def recipe(self, kind, times=8, source='-', **options):
        return join.Recipe('32x32-0123456789abcdef', kind, times, source, options)

    def make(self, original, *args, **options):
        return join.texture(original, self.recipe(*args, **options), self.library)

    def test_shrunk_it_is_the_original(self):
        ground = noisy(32, 32)
        for way in ('detail', 'pieces'):
            r = measure.compare(ground, self.make(ground, 'surface', source='ground', way=way))
            self.assertTrue(r.ok, (way, r))
        self.assertTrue(measure.compare(ground, self.make(ground, 'smooth')).ok)
        sign = join.svg(self.svg, 64, 32)
        new = self.make(sign, 'draw', source=str(self.svg))
        self.assertTrue(measure.compare(sign, new, measure.edges(sign)).ok)
        tree = self.tree()
        self.assertTrue(measure.compare(tree, self.make(tree, 'cutout', source='leaves')).ok)

    @staticmethod
    def tree():
        tree = noisy(64, 64)
        y, x = np.mgrid[0:64, 0:64]
        tree[(x - 32) ** 2 + (y - 32) ** 2 > 24 ** 2] = (70, 80, 30, 0)
        return tree

    def test_a_repeating_side_repeats(self):
        for way in ('detail', 'pieces'):
            new = self.make(noisy(32, 32), 'surface', source='ground', way=way, wrap='xy').astype(int)
            for a in (new, new.transpose(1, 0, 2)):
                steps = np.abs(np.diff(a[..., :3], axis=1)).mean((0, 2))
                seam = np.abs(a[:, 0, :3] - a[:, -1, :3]).mean()
                self.assertLessEqual(seam, steps.max(), way)

    def test_parts_do_not_bleed(self):
        sheet = np.zeros((32, 64, 4), np.uint8)
        sheet[:, :32], sheet[:, 32:] = (200, 0, 0, 255), (0, 0, 200, 255)
        new = self.make(sheet, 'smooth', parts='0.0.32.32+32.0.32.32', wrap='none').astype(int)
        self.assertLess(new[:, :31 * 8, 2].max(), 12)
        self.assertLess(new[:, 33 * 8:, 0].max(), 12)

    def test_opaque_alpha_128_stays_128(self):
        ground = noisy(32, 32)
        ground[..., 3] = 128
        for kind, source in (('smooth', '-'), ('surface', 'ground')):
            self.assertEqual(set(np.unique(self.make(ground, kind, source=source)[..., 3])), {128}, kind)

    def test_clear_pixels_keep_their_colour(self):
        new = self.make(self.tree(), 'cutout', source='leaves')
        self.assertEqual(new[4, 4].tolist(), [70, 80, 30, 0])

    def test_a_cutout_keeps_its_outline(self):
        tree = self.tree()
        new = self.make(tree, 'cutout', source='leaves')
        cover = (new[..., 3] > 127).mean()
        self.assertAlmostEqual(cover, (tree[..., 3] > 127).mean(), delta=0.03)

    def test_worn_paint_shows_the_ground(self):
        self.svg.write_text('<svg xmlns="http://www.w3.org/2000/svg" width="32" height="32"><rect width="32" height="32" fill="#444"/>'
                            '<g id="paint"><rect width="16" height="32" fill="#eee"/></g></svg>')
        line = join.svg(self.svg, 32, 32)
        new = self.make(line, 'draw', source=str(self.svg), over='ground', gain=0, least=0.01, own=0, wear=0.2)
        gone = (new[:, 16:112, 0] < 150).mean()
        self.assertGreater(gone, 0.02)
        self.assertLess(gone, 0.3)
        self.assertLess(new[:, 144:, 0].max(), 110)

    def test_same_name_same_picture(self):
        ground = noisy(32, 32)
        for way in ('detail', 'pieces'):
            self.assertTrue(np.array_equal(self.make(ground, 'surface', source='ground', way=way),
                                           self.make(ground, 'surface', source='ground', way=way)))

    def test_dither_does_not_come_back(self):
        y, x = np.mgrid[0:32, 0:32]
        checker = np.where(((x + y) % 2 == 0)[..., None], (100, 100, 100, 255), (116, 116, 116, 255)).astype(np.uint8)
        new = self.make(checker, 'smooth', grain=0)
        self.assertLessEqual(int(new[..., 0].max()) - int(new[..., 0].min()), 6)

    def test_thin_bars_keep_their_colour(self):
        self.svg.write_text('<svg xmlns="http://www.w3.org/2000/svg" width="32" height="32">'
                            + ''.join(f'<rect x="{x}" width="1" height="32" fill="#404040"/>' for x in range(2, 32, 6)) + '</svg>')
        fence = join.svg(self.svg, 32, 32).copy()
        fence[fence[..., 3] == 0] = (230, 230, 230, 0)
        new = self.make(fence, 'draw', source=str(self.svg), wrap='none')
        self.assertLess(new[new[..., 3] > 200][:, :3].max(), 80)
        self.assertLess(new[new[..., 3] == 0][:, :3].max(), 80)  # no light rim from afar

    def test_pure_white_has_no_holes(self):
        white = np.full((32, 32, 4), 255, np.uint8)
        white[:8] = noisy(8, 32)
        self.assertGreater(self.make(white, 'surface', source='ground', wrap='none')[160:, :, :3].min(), 225)

    def test_bands_lie_side_by_side(self):
        self.library['smooth'] = (np.full((512, 512, 4), 128, np.uint8), 256.0)
        ground = noisy(32, 32)
        new = self.make(ground, 'surface', source='ground:16+smooth:32', own=0, least=8)[..., 0].astype(float)
        lively = [np.abs(np.diff(part, axis=1)).mean() for part in (new[:, 16:100], new[:, 156:240])]
        self.assertGreater(lively[0], 2 * lively[1])

    def test_a_shadow_gets_no_darker(self):
        tree = np.zeros((32, 32, 4), np.uint8)
        tree[4:28, 6:26, 3] = 70
        self.library['tree'] = (np.asarray(join.Image.fromarray(np.where(tree > 0, 255, 0).astype(np.uint8)).resize((256, 256))), 1.0)
        new = self.make(tree, 'model', source='tree', colours='flat')
        self.assertAlmostEqual(new[..., 3].mean(), tree[..., 3].mean(), delta=2)
        self.assertLessEqual(new[..., 3].max(), 72)

    def test_256_wide_asked_16_gives_2048(self):
        self.assertEqual(self.make(noisy(64, 256), 'smooth', 16).shape, (512, 2048, 4))


if __name__ == '__main__':
    unittest.main()
