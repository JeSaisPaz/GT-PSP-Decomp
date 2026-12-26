/* GT PSP EBOOT 0x000e0b6c - virtual call through slot 0x60 */
#include "r2_rem_ops.h"

void r2_rem_000e0b6c_op(GenPtr_000e0b6c *value, u32 value2, u32 value3)
{
  (void) value2;
  GenObj_000e0b6c *object = GT_LOAD_P(GenObj_000e0b6c, value->f_0);

  GT_LOAD_FN(GenVfn_000e0b6c_1, GT_LOAD_P(GenVt_000e0b6c, object->f_0)->f_60)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  return;
}
