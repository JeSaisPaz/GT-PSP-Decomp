/* GT PSP EBOOT 0x000e735c - virtual call through slot 0x44 */
#include "r2_rem_ops.h"

u32 r2_rem_000e735c_op(GenPtr_000e735c *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  GenObj_000e735c *object = GT_LOAD_P(GenObj_000e735c, value->f_538);

  GT_LOAD_FN(GenVfn_000e735c_1, GT_LOAD_P(GenVt_000e735c, object->f_0)->f_44)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6, fvalue7, fvalue8);
  return 1;
}
