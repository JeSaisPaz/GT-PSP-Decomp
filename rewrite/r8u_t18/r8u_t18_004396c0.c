/* GT PSP EBOOT 0x004396c0 - leaf helper */
#include "r8u_t18.h"

void r8u_t18_004396c0(u32 value, GenObj_t18_arg1_5756b9 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_004396c0_1, GT_LOAD_P(GenVt_004396c0_object2, object2->f_0)->f_18)(object2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
