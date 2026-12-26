/* GT PSP EBOOT 0x000a4e08 - virtual call through slot 0x64 */
#include "r2_rem_ops.h"

void *r2_rem_000a4e08_op(GenPtr_000a4e08 *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_000a4e08 *object = GT_LOAD_P(GenObj_000a4e08, value->f_8);

  return GT_LOAD_FN(GenVfn_000a4e08_1, GT_LOAD_P(GenVt_000a4e08, object->f_0)->f_64)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
}
