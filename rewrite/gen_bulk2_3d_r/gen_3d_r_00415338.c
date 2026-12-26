/* GT PSP EBOOT 0x00415338 - leaf helper */
#include "gen_bulk2_3d_r.h"

void gen_3d_r_00415338(GenVtObj_3d_r_004ccd70 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ccdd0);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
