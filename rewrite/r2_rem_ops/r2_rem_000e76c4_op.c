/* GT PSP EBOOT 0x000e76c4 - virtual call through slot 0xe0 */
#include "r2_rem_ops.h"

void *r2_rem_000e76c4_op(GenPtr_000e76c4 *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_000e76c4 *object = GT_LOAD_P(GenObj_000e76c4, value->f_538);

  return GT_LOAD_FN(GenVfn_000e76c4_1, GT_LOAD_P(GenVt_000e76c4, object->f_0)->f_e0)(object, value2, gt_ptr_from_u32(value3), value4);
}
