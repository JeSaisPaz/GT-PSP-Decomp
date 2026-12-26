/* GT PSP EBOOT 0x003d9714 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d9714(GenObj_3d_c_arg0_2cf0f8 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c2130);
  GT_STORE_P(object->f_2c , gen_tbl_004c2130);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
