/* GT PSP EBOOT 0x000e0704 - virtual call through slot 0x88 */
#include "r2_rem_ops.h"

void r2_rem_000e0704_op(GenPtr_000e0704 *value, u32 value2)
{
  GenObj_000e0704 *object = GT_LOAD_P(GenObj_000e0704, value->f_0);

  GT_LOAD_FN(GenVfn_000e0704_1, GT_LOAD_P(GenVt_000e0704, object->f_0)->f_88)(object, gt_ptr_from_u32(value2));
  return;
}
