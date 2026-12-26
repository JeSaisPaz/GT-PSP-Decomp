import os
import shutil
import tempfile
import unittest

from tools.gen import float_args as fa

HEADER = '''#ifndef UNIT_FA_H
#define UNIT_FA_H
#include "../include/gt_types.h"
#include "../include/gt_fpu.h"
#define GenBitsF32 gt_fpu_from_bits
typedef struct Obj { u32 u32_10; } Obj;
typedef u32 (*FnPtr_00100000_ptr_0)(void *);
extern void FUN_00283eec(u32 value, void *object2);
#endif
'''
SOURCE = '''/* GT PSP EBOOT 0x00100000 - test */
#include "unit_fa.h"
void unit_fa_00100000(Obj *obj, void *fp, u32 *out);
void unit_fa_00100000(Obj *obj, void *fp, u32 *out)
{
  u32 frame[4];
  u32 result;
  result = ((FnPtr_00100000_ptr_0) fp)(obj);
  FUN_00283eec(result, frame);
  FUN_00283eec(obj->u32_10, frame);
  FUN_00283eec(0x3f800000, frame);
  out[0] = result;
}
'''


class FakeEboot:
    """The EBOOT caller sets $f12 from the indirect call's $f0, then a field (lwc1), then a GPR."""

    class inputs:
        @staticmethod
        def argmask_for(addr):
            return None

    def jal_sites(self, addr, target):
        return [10, 20, 30] if target == 0x283eec else []

    def f_origin(self, addr, k, reg='f12'):
        return {10: ('callret', 9), 20: ('lwc1', 19), 30: ('mtc1', 29)}[k]


class TestFloatArgs(unittest.TestCase):
    def test_literal_is_exact_or_bits(self):
        self.assertEqual(fa.float_literal(0x3f800000), '1.0f')
        self.assertEqual(fa.float_literal(0x42700000), '60.0f')
        self.assertEqual(fa.float_literal(0), '0.0f')
        self.assertIsNone(fa.float_literal(0x40490fdb))      # pi has no short exact decimal
        self.assertIsNone(fa.float_literal(0x7fc00000))      # NaN

    def test_view_swap_and_site_conversions(self):
        old_root = fa.ROOT
        with tempfile.TemporaryDirectory() as td:
            os.makedirs(os.path.join(td, 'rewrite', 'unit_fa'))
            shutil.copytree(os.path.join(old_root, 'rewrite', 'include'), os.path.join(td, 'rewrite', 'include'))
            open(os.path.join(td, 'rewrite', 'unit_fa', 'unit_fa.h'), 'w').write(HEADER)
            open(os.path.join(td, 'rewrite', 'unit_fa', 'unit_fa_00100000.c'), 'w').write(SOURCE)
            fa.ROOT = td
            try:
                canon = {0x283eec: ('void', [('ptr', 'out_slot'), ('float', 'value')])}
                rep = fa.process_folder('unit_fa', FakeEboot(), canon, set())
            finally:
                fa.ROOT = old_root
        self.assertEqual(rep['manual'], [])
        self.assertEqual(rep['compile_errors'], [])
        hdr = next(iter(rep['_headers'].values()))
        src = next(iter(rep['_cfiles'].values()))
        self.assertIn('extern void FUN_00283eec(void *out_slot, float value);', hdr)
        self.assertIn('typedef float (*FnPtr_00100000_ptr_0)(void *);', hdr)
        self.assertIn('  float result;', src)
        self.assertIn('FUN_00283eec(frame, result);', src)
        self.assertIn('FUN_00283eec(frame, GenBitsF32(obj->u32_10));', src)
        self.assertIn('FUN_00283eec(frame, 1.0f);', src)
        self.assertIn('out[0] = gt_fpu_bits(result);', src)   # other reads keep the bits


if __name__ == '__main__':
    unittest.main()
