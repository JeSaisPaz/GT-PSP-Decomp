import json
import os
import subprocess
import sys
import tempfile
import unittest

from tools.gen import generate as genmod

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))


class TestInventoryBands(unittest.TestCase):
    def test_band_bounds_cover_full_eboot(self):
        self.assertTrue(hasattr(genmod, 'BAND_BOUNDS'))
        self.assertEqual(len(genmod.BAND_BOUNDS), 18)
        self.assertEqual(genmod.BAND_BOUNDS['b00'], (0x00000000, 0x0003ffff))
        self.assertEqual(genmod.BAND_BOUNDS['b17'], (0x00440000, 0x0047ffff))

    def test_cli_inventory_all_counts_all_functions(self):
        r = subprocess.run([sys.executable, '-m', 'tools.gen.cli', 'inventory', '--all'],
                           cwd=ROOT, capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)
        data = json.loads(r.stdout)
        self.assertIn('_total', data)
        tot = data['_total']
        n = sum(1 for l in open(os.path.join(ROOT, 'decomp', 'functions.jsonl')) if l.strip())
        self.assertEqual(tot['total'], n)
        self.assertEqual(tot['readable'] + tot['mechanical'] + tot['unwritten'], n)

    def test_cli_list_unwritten_band(self):
        with tempfile.TemporaryDirectory() as td:
            out = os.path.join(td, 'b04.lst')
            r = subprocess.run([sys.executable, '-m', 'tools.gen.cli', 'list-unwritten',
                                '--band', 'b04', '--out', out],
                               cwd=ROOT, capture_output=True, text=True)
            self.assertEqual(r.returncode, 0, r.stderr)
            lines = [l.strip() for l in open(out) if l.strip() and not l.startswith('#')]
            for l in lines[:10]:
                addr = int(l.split()[0], 16)
                self.assertGreaterEqual(addr, 0x100000)
                self.assertLessEqual(addr, 0x13ffff)


if __name__ == '__main__':
    unittest.main()
