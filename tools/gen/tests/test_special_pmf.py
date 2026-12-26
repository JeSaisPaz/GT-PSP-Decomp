import tempfile
import unittest

from tools.gen import generate as genmod
from tools.gen import inputs as inp


class TestSpecialPmf(unittest.TestCase):
    def test_range_search_is_not_a_pmf_template(self):
        # 0x330fd4 reads a member-function-pointer-like `>> 1` but is a 244-byte binary search:
        # it must be translated, not replaced by the dispatch template.
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(inp.Inputs(), stage_root=td)
            res = g.folder('unit_pmf', [0x00330fd4], topic='unit_pmf', prefix='gen')
            self.assertEqual([r.status for r in res], ['generated'])
            src = open('%s/unit_pmf/%s.c' % (td, res[0].name)).read()
            self.assertNotIn('member-function dispatch', src)


if __name__ == '__main__':
    unittest.main()
