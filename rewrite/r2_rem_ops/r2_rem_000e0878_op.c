/* GT PSP EBOOT 0x000e0878 - virtual call through slot 0x70 */
#include "r2_rem_ops.h"

void r2_rem_000e0878_op(GenPtr_000e0878 *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  GenObj_000e0878 *object = GT_LOAD_P(GenObj_000e0878, value->f_0);

  GT_LOAD_FN(GenVfn_000e0878_1, GT_LOAD_P(GenVt_000e0878, object->f_0)->f_70)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5);
  return;
}
