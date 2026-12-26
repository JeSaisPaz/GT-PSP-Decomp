/* GT PSP EBOOT 0x0041689c - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_0041689c(GenVtObj_3d_s_004cde18 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cde18);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
