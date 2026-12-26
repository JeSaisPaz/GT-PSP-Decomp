/* GT PSP EBOOT 0x000e03a8 - virtual call through slot 0x18 */
#include "r2_rem_ops.h"

u64 r2_rem_000e03a8_op(GenPtr_000e03a8 *value, u32 value2_word, u32 value3, u32 value4)
{
  u8 value2 = (u8) value2_word;
  GenObj_000e03a8 *object = GT_LOAD_P(GenObj_000e03a8, value->f_0);

  return GT_LOAD_FN(GenVfn_000e03a8_1, GT_LOAD_P(GenVt_000e03a8, object->f_0)->f_18)(object, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
}
