/* GT PSP EBOOT 0x000e6b20 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e6b20_op(GenObj_rem_arg0_d542ec *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  s32 state;
  state = GT_LOAD_FN(GenVfn_000e6b20_1, GT_LOAD_P(GenVt_000e6b20_object, object->f_0)->f_34)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  if (state == 0)
  {
    object->f_574 = 0;
    object->f_560 = 0;
    object->f_564 = 0;
    object->f_568 = 0;
    object->f_570 = 0;
  }
  else
    if (object->f_530 == 0)
  {
    object->f_530 = 3;
  }
  return 1;
}
