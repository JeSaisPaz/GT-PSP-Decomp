/* GT PSP EBOOT 0x00360114 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_00360114(GenVtObj_33_g_004d8110 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d8070);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
