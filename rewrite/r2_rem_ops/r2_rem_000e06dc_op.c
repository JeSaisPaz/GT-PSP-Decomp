/* GT PSP EBOOT 0x000e06dc - virtual call through slot 0x80 */
#include "r2_rem_ops.h"

u32 r2_rem_000e06dc_op(GenPtr_000e06dc *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  GenObj_000e06dc *object = GT_LOAD_P(GenObj_000e06dc, value->f_0);

  return GT_LOAD_FN(GenVfn_000e06dc_1, GT_LOAD_P(GenVt_000e06dc, object->f_0)->f_80)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5);
}
