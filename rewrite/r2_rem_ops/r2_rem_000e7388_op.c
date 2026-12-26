/* GT PSP EBOOT 0x000e7388 - virtual call through slot 0xb4 */
#include "r2_rem_ops.h"

u32 r2_rem_000e7388_op(GenPtr_000e7388 *value)
{
  GenObj_000e7388 *object = GT_LOAD_P(GenObj_000e7388, value->f_538);

  return GT_LOAD_FN(GenVfn_000e7388_1, GT_LOAD_P(GenVt_000e7388, object->f_0)->f_b4)(object);
}
