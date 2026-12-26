/* GT PSP EBOOT 0x00383514 - leaf helper */
#include "gen_bulk2_33_m.h"

u32 gen_33_m_00383514(u32 value, GenObj_33_m_arg1_91f9fe *object2, u32 value3)
{
  GT_LOAD_FN(GenVfn_00383514_1, GT_LOAD_P(GenVt_00383514_object2, object2->f_0)->f_9c)(gt_ptr_from_u32(value), object2, gt_ptr_from_u32(value3));
  return value;
}
