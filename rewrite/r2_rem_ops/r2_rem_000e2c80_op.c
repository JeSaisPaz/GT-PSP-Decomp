/* GT PSP EBOOT 0x000e2c80 - check entry active flag under lock */
#include "r2_rem_ops.h"

u32 r2_rem_000e2c80_op(GenSelf_000e2c80 *value, u32 value2)
{
  GenObj_000e2c80 *object = GT_LOAD_P(GenObj_000e2c80, value->f_0);
  GenEntry_000e2c80 *entry;
  u32 result = 0;

  gen_callee_a875ed_003304e0(&object->f_ec);
  entry = GT_LOAD_FN(GenVfn_000e2c80_1, GT_LOAD_P(GenVt_000e2c80, object->f_0)->f_50)(object, value2);
  if (entry != 0 && entry->f_6 != 0)
    result = 1;
  object = GT_LOAD_P(GenObj_000e2c80, value->f_0);
  gen_callee_bdf83c_0033057c(&object->f_ec);
  return result;
}
