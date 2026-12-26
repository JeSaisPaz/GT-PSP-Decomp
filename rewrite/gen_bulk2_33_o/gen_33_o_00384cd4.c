/* GT PSP EBOOT 0x00384cd4 - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_00384cd4(GenObj_33_o_arg0_c7cafe *object, u32 value2, u32 value3)
{
  (void) value2;
  gen_callee_00384c94(object, gt_ptr_from_u32(value2));
  object->f_10 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004b8d48);
  return;
}
