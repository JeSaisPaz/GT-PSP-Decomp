/* GT PSP EBOOT 0x000e2648 - guarded virtual call after preparation */
#include "r2_rem_ops.h"

void r2_rem_000e2648_op(GenSelf_000e2648 *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_000e2648 *object;

  if (r2_ext_000e111c(value) == 0)
    return;
  r2_ext_000e2548(value);
  object = GT_LOAD_P(GenObj_000e2648, value->f_0);
  GT_LOAD_FN(GenVfn_000e2648_1, GT_LOAD_P(GenVt_000e2648, object->f_0)->f_6c)(object, value2, value3, value4);
  return;
}
