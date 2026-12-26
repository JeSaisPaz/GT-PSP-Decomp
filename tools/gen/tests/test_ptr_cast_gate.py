import os
import shutil
import subprocess
import tempfile
import unittest

from tools.gen import check as gen_check
from tools.gen import translate as gen_translate

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))


class TestPtrCastGate(unittest.TestCase):
    def setUp(self):
        self.tmp_sub = '_tmp_test_ptr_cast_gate'
        self.tmp_dir = os.path.join(ROOT, 'rewrite', self.tmp_sub)
        if os.path.exists(self.tmp_dir):
            shutil.rmtree(self.tmp_dir)
        os.makedirs(self.tmp_dir)

    def tearDown(self):
        if os.path.exists(self.tmp_dir):
            shutil.rmtree(self.tmp_dir)

    def test_emit_header_has_no_ptr_cast_pragmas(self):
        with tempfile.TemporaryDirectory() as td:
            gen_translate.emit_header('unit_test', td, [], [], ['void f_00000001(void);'], header_name='unit_test')
            hdr = open(os.path.join(td, 'unit_test.h')).read()
            self.assertNotIn('-Wpointer-to-int-cast', hdr)
            self.assertNotIn('-Wint-to-pointer-cast', hdr)

    def test_new_c_file_with_ptr_cast_pragma_fails_both_gates(self):
        h_path = os.path.join(self.tmp_dir, 't.h')
        c_path = os.path.join(self.tmp_dir, 't_00000001.c')
        with open(h_path, 'w') as f:
            f.write('#include "../include/gt_types.h"\nvoid t_00000001(void);\n')
        with open(c_path, 'w') as f:
            f.write('#include "t.h"\n#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"\nvoid t_00000001(void) {}\n')
        ok, msgs = gen_check.check_file(c_path)
        self.assertFalse(ok, f'gen_check unexpectedly passed: {msgs}')
        self.assertTrue(any('pointer-cast pragma' in m for m in msgs), msgs)
        r = subprocess.run(['bash', 'rewrite/check.sh', self.tmp_sub], cwd=ROOT, capture_output=True, text=True)
        self.assertNotEqual(r.returncode, 0, f'rewrite/check.sh unexpectedly passed:\n{r.stdout}\n{r.stderr}')
        self.assertIn('pointer-cast pragma', r.stdout + r.stderr)

    def test_new_header_with_int_to_ptr_pragma_fails_both_gates(self):
        h_path = os.path.join(self.tmp_dir, 't.h')
        c_path = os.path.join(self.tmp_dir, 't_00000002.c')
        with open(h_path, 'w') as f:
            f.write('#include "../include/gt_types.h"\n#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"\nvoid t_00000002(void);\n')
        with open(c_path, 'w') as f:
            f.write('#include "t.h"\nvoid t_00000002(void) {}\n')
        ok, msgs = gen_check.check_file(c_path)
        self.assertFalse(ok, f'gen_check unexpectedly passed: {msgs}')
        self.assertTrue(any('pointer-cast pragma' in m for m in msgs), msgs)
        r = subprocess.run(['bash', 'rewrite/check.sh', self.tmp_sub], cwd=ROOT, capture_output=True, text=True)
        self.assertNotEqual(r.returncode, 0, f'rewrite/check.sh unexpectedly passed:\n{r.stdout}\n{r.stderr}')
        self.assertIn('pointer-cast pragma', r.stdout + r.stderr)

    def test_allowlisted_legacy_folder_still_passes(self):
        r = subprocess.run(['bash', 'rewrite/check.sh', 'gen_sg2_hard1'], cwd=ROOT, capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, f'allowlisted folder failed:\n{r.stdout}\n{r.stderr}')


if __name__ == '__main__':
    unittest.main()
