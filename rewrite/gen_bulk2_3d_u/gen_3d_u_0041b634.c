/* GT PSP EBOOT 0x0041b634 - leaf helper */
#include "gen_bulk2_3d_u.h"

void gen_3d_u_0041b634(GenObj_3d_u_arg0_879012 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  if (object == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0041b634_1, GT_LOAD_P(GenVt_0041b634_object, object->f_0)->f_4)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
