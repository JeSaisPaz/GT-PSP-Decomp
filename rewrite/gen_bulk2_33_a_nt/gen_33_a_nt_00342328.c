/* GT PSP EBOOT 0x00342328 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void *gen_33_a_nt_00342328(GenObj_33_a_nt_arg0_8cbbf9 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GT_LOAD_FN(GenVfn_00342328_1, GT_LOAD_P(GenVt_00342328_object, object->f_0)->f_14)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  object->f_8c = 0;
  GT_LOAD_FN(GenVfn_00342328_2, GT_LOAD_P(GenVt_00342328_object, object->f_0)->f_4c)(object);
  return GT_LOAD_FN(GenVfn_00342328_2, GT_LOAD_P(GenVt_00342328_object, object->f_0)->f_18)(object);
}
