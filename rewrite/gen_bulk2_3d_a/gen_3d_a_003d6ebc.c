/* GT PSP EBOOT 0x003d6ebc - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d6ebc(u32 value, GenObj_3d_a_arg1_98b0a7 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003d6ebc_1, GT_LOAD_P(GenVt_003d6ebc_object2, object2->f_0)->f_8)(object2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  return;
}
