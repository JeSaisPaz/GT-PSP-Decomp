/* GT PSP EBOOT 0x000a4de0 - virtual call through slot 0x84 */
#include "r2_rem_ops.h"

void *r2_rem_000a4de0_op(GenPtr_000a4de0 *value, u32 value2, u32 value3, u32 value4, float fvalue5, float fvalue6)
{
  GenObj_000a4de0 *object = GT_LOAD_P(GenObj_000a4de0, value->f_8);

  return GT_LOAD_FN(GenVfn_000a4de0_1, GT_LOAD_P(GenVt_000a4de0, object->f_0)->f_84)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, fvalue5, fvalue6);
}
