/* GT PSP EBOOT 0x000e6ba0 - virtual call through slot 0xa4 */
#include "r2_rem_ops.h"

void *r2_rem_000e6ba0_op(GenPtr_000e6ba0 *value, u32 value2, u32 value3, float fvalue4)
{
  GenObj_000e6ba0 *object = GT_LOAD_P(GenObj_000e6ba0, value->f_538);

  return GT_LOAD_FN(GenVfn_000e6ba0_1, GT_LOAD_P(GenVt_000e6ba0, object->f_0)->f_a4)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
}
