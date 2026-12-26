/* GT PSP EBOOT 0x000e1750 - check virtual readiness and state counters */
#include "r2_rem_ops.h"

u32 r2_rem_000e1750_op(GenSelf_000e1750 *value)
{
  GenObj_000e1750 *object = GT_LOAD_P(GenObj_000e1750, value->f_0);

  if (GT_LOAD_FN(GenVfn_000e1750_1, GT_LOAD_P(GenVt_000e1750, object->f_0)->f_38)(object) == 0)
    return 1;
  if (object->f_523 == 0)
    return 1;
  if (object->f_548 == -1)
    return 1;
  if (object->f_548 != object->f_54c)
    return 1;
  if (object->f_550 >= 2)
    return 0;
  return 1;
}
