/* GT PSP EBOOT 0x000e2f94 - lookup entry under lock and read signed field */
#include "r2_rem_ops.h"

s32 r2_rem_000e2f94_op(GenSelf_000e2f94 *value, u32 value2)
{
  GenObj_000e2f94 *object = GT_LOAD_P(GenObj_000e2f94, value->f_0);
  GenEntry_000e2f94 *entry;
  s32 result = 0;

  gen_callee_a875ed_003304e0(&object->f_ec);
  entry = GT_LOAD_FN(GenVfn_000e2f94_1, GT_LOAD_P(GenVt_000e2f94, object->f_0)->f_50)(object, value2);
  if (entry != 0)
    result = entry->f_1c;
  gen_callee_bdf83c_0033057c(&object->f_ec);
  return result;
}
