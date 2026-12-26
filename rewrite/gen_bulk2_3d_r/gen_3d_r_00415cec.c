/* GT PSP EBOOT 0x00415cec - leaf helper */
#include "gen_bulk2_3d_r.h"

void gen_3d_r_00415cec(GenObj_3d_r_arg0_dc531b *object, u32 value2, u8 value3)
{
  (void) value2;
  gen_callee_00415cac(object, gt_ptr_from_u32(value2));
  object->f_10 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004cce30);
  return;
}
