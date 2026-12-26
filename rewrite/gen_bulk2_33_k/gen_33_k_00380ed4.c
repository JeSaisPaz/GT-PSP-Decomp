/* GT PSP EBOOT 0x00380ed4 - leaf helper */
#include "gen_bulk2_33_k.h"

void gen_33_k_00380ed4(GenObj_33_k_arg0_c7cafe *object, u32 value2, u32 value3)
{
  (void) value2;
  gen_callee_00380e44(object, gt_ptr_from_u32(value2));
  object->f_10 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004b2b58);
  return;
}
