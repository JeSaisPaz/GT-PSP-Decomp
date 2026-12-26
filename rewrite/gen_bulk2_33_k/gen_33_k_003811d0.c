/* GT PSP EBOOT 0x003811d0 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_003811d0(u32 value, GenObj_33_k_arg1_fdb675 *object2, u32 value3)
{
  GT_LOAD_FN(GenVfn_003811d0_1, GT_LOAD_P(GenVt_003811d0_object2, object2->f_0)->f_9c)(gt_ptr_from_u32(value), object2, gt_ptr_from_u32(value3));
  return value;
}
