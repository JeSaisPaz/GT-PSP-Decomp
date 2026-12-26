import os
import shutil
import tempfile
import unittest

from tools.gen import float_args as fa
from tools.gen import passthru_args as pt

HEADER = '''#ifndef UNIT_PT_H
#define UNIT_PT_H
#include "../include/gt_types.h"
extern void FUN_00294674(void *object);
#endif
'''
CALLER = '''/* GT PSP EBOOT 0x00296a30 - test */
#include "unit_pt.h"
void unit_pt_00296a30(u32 value, u32 value2, void *slot);
void unit_pt_00296a30(u32 value, u32 value2, void *slot)
{
  (void) value;
  FUN_00294674(slot);
}
'''
CANON = '''/* GT PSP EBOOT 0x00294674 - test */
void adhoc_as_class_00294674(void *out_slot, void *source_slot) { (void) out_slot; (void) source_slot; }
'''


class FakeEboot:
    """0x296a30 calls 0x294674 once and leaves its incoming a1 in a1 (a pass-through)."""

    class inputs:
        @staticmethod
        def argmask_for(addr):
            return 0x0003 if addr == 0x294674 else None

    def jal_sites(self, addr, target):
        return [5] if (addr, target) == (0x296a30, 0x294674) else []

    def f_origin(self, addr, k, reg='f12'):
        return ('param', None) if reg == 'a1' else ('move', 4)


class TestPassthruArgs(unittest.TestCase):
    def test_forwarded_parameter_is_passed(self):
        old_root = (pt.ROOT, fa.ROOT)
        with tempfile.TemporaryDirectory() as td:
            for d in ('unit_pt', 'adhoc'):
                os.makedirs(os.path.join(td, 'rewrite', d))
            shutil.copytree(os.path.join(old_root[0], 'rewrite', 'include'), os.path.join(td, 'rewrite', 'include'))
            open(os.path.join(td, 'rewrite', 'unit_pt', 'unit_pt.h'), 'w').write(HEADER)
            open(os.path.join(td, 'rewrite', 'unit_pt', 'unit_pt_00296a30.c'), 'w').write(CALLER)
            open(os.path.join(td, 'rewrite', 'adhoc', 'as_class.c'), 'w').write(CANON)
            pt.ROOT = fa.ROOT = td
            try:
                rows = {0x294674: 'rewrite/adhoc/as_class.c', 0x296a30: 'rewrite/unit_pt/unit_pt_00296a30.c'}
                rep = pt.process_folder('unit_pt', FakeEboot(), rows, (0x240000, 0x480000))
            finally:
                pt.ROOT, fa.ROOT = old_root
        self.assertEqual(rep['manual'], [])
        hdr = next(iter(rep['_h'].values()))
        src = next(iter(rep['_c'].values()))
        self.assertIn('extern void FUN_00294674(void *object, void *source_slot);', hdr)
        self.assertIn('FUN_00294674(slot, gt_ptr_from_u32(value2));', src)


if __name__ == '__main__':
    unittest.main()
