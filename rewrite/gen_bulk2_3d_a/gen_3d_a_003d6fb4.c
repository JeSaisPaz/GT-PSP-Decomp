/* GT PSP EBOOT 0x003d6fb4 - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d6fb4(GenObj_3d_a_arg0_dc531b *object, u32 value2, u8 value3)
{
  (void) value2;
  gen_callee_003d6f74(object, gt_ptr_from_u32(value2));
  object->f_10 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004c16a8);
  return;
}
