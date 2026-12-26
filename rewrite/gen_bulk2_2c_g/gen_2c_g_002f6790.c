/* GT PSP EBOOT 0x002f6790 - leaf helper */
#include "gen_bulk2_2c_g.h"

void *gen_2c_g_002f6790(void *value, GenObj_2c_g_arg1_d35ca0 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  void *handle;
  handle = GT_LOAD_FN(GenVfn_002f6790_1, GT_LOAD_P(GenVt_002f6790_object2, object2->f_0)->f_40)(object2, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), value6, fvalue7);
  gen_callee_00375bac(value, handle, 0x88);
  return value;
}
