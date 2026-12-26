/* GT PSP EBOOT 0x000e2d90 - lock entry and read 64-bit timing value */
#include "r2_rem_ops.h"

u64 r2_rem_000e2d90_op(GenSelf_000e2d90 *value, u32 value2)
{
  GenObj_000e2d90 *object = GT_LOAD_P(GenObj_000e2d90, value->f_0);
  GenEntry_000e2d90 *entry;
  u32 low = 0;
  u32 high = 0;

  gen_callee_a875ed_003304e0(&object->f_ec);
  entry = GT_LOAD_FN(GenVfn_000e2d90_1, GT_LOAD_P(GenVt_000e2d90, object->f_0)->f_50)(object, value2);
  if (entry != 0)
  {
    low = entry->f_20;
    high = entry->f_24;
  }
  object = GT_LOAD_P(GenObj_000e2d90, value->f_0);
  gen_callee_bdf83c_0033057c(&object->f_ec);
  return ((u64)high << 32) | (u64)low;
}
