/* GT PSP EBOOT 0x000e772c - virtual call through slot 0xb0 */
#include "r2_rem_ops.h"

void *r2_rem_000e772c_op(GenPtr_000e772c *value, u32 value2, u32 value3)
{
  GenObj_000e772c *object = GT_LOAD_P(GenObj_000e772c, value->f_538);

  return GT_LOAD_FN(GenVfn_000e772c_1, GT_LOAD_P(GenVt_000e772c, object->f_0)->f_b0)(object, gt_ptr_from_u32(value2), value3);
}
