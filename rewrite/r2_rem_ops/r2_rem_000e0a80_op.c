/* GT PSP EBOOT 0x000e0a80 - virtual call through slot 0x5c */
#include "r2_rem_ops.h"

u32 r2_rem_000e0a80_op(GenPtr_000e0a80 *value)
{
  GenObj_000e0a80 *object = GT_LOAD_P(GenObj_000e0a80, value->f_0);

  return GT_LOAD_FN(GenVfn_000e0a80_1, GT_LOAD_P(GenVt_000e0a80, object->f_0)->f_5c)(object);
}
