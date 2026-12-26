/* GT PSP EBOOT 0x000e0aa8 - virtual readiness query with state flags */
#include "r2_rem_ops.h"

u32 r2_rem_000e0aa8_op(GenSelf_000e0aa8 *value)
{
  GenObj_000e0aa8 *object = GT_LOAD_P(GenObj_000e0aa8, value->f_0);

  if (GT_LOAD_FN(GenVfn_000e0aa8_1, GT_LOAD_P(GenVt_000e0aa8, object->f_0)->f_38)(object) == 0 || object->f_525 == 0 || object->f_526 == 0)
    return 0;
  return 1;
}
