/* GT PSP EBOOT 0x00439878 - leaf helper */
#include "r8u_t19.h"

void r8u_t19_00439878(u32 value, GenObj_t19_arg1_525e88 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00439878_1, GT_LOAD_P(GenVt_00439878_object2, object2->f_0)->f_18)(object2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
