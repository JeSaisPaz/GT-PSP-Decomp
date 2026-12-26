import tempfile
import unittest

from tools.gen import check as checkmod
from tools.gen import generate as genmod
from tools.gen import inputs as inp


class TestPtrCleanups(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.inputs = inp.Inputs()

    def _check_addr(self, addr, tag):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder(tag, [addr], topic=tag, prefix='gen')
            res = checkmod.check_folder(tag, stage_root=td, jobs=1)
            self.assertEqual(len(res), 1)
            nm, v = next(iter(res.items()))
            self.assertTrue(v['ok'], f'{nm} failed: {v["messages"]}')

    def test_ptr_null_compare_unwraps_u32_cast(self):
        self._check_addr(0x0010ef40, 'unit_cmp0')

    def test_void_ptr_deref_casted(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_vderef', [0x00100530], topic='unit_vderef', prefix='gen')
            res = checkmod.check_folder('unit_vderef', stage_root=td, jobs=1)
            for nm, v in res.items():
                self.assertFalse(any("dereferencing 'void *'" in m for m in v['messages']), v['messages'])

    def test_char_ptr_sign_assignment_casted(self):
        self._check_addr(0x0010c6a4, 'unit_csign')

    def test_ptr_arith_in_deref_uses_u8_ptr_not_s32(self):
        self._check_addr(0x00340348, 'unit_pa1')

    def test_vtable_tbl_extern_assigned_to_vtable_ptr(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_vtbl', [0x003c8de4], topic='unit_vtbl', prefix='gen')
            src = open(f'{td}/unit_vtbl/gen_unit_vtbl_003c8de4.c').read()
            self.assertIn('(void *) gen_tbl_004c0310', src)
            res = checkmod.check_folder('unit_vtbl', stage_root=td, jobs=1)
            for nm, v in res.items():
                self.assertFalse(any('incompatible-pointer-types' in m for m in v['messages']), v['messages'])

    def test_ptr_arg_promotes_extern_param_not_s32_cast(self):
        self._check_addr(0x00342d9c, 'unit_parg')


if __name__ == '__main__':
    unittest.main()
