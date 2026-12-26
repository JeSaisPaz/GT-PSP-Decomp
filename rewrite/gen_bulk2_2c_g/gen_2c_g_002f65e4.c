/* GT PSP EBOOT 0x002f65e4 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f65e4(GenObj_2c_g_arg0_352187 *object, u32 value2, u32 value3, u32 value4, float fvalue5)
{
  void *handle;
  (void) value2;
  handle = GT_LOAD_FN(GenVfn_002f65e4_1, GT_LOAD_P(GenVt_002f65e4_object, object->f_0)->f_40)(object, value3, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), fvalue5);
  gen_callee2_0034e578(handle);
  return;
}
