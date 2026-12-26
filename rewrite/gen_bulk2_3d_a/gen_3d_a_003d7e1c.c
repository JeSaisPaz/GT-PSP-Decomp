/* GT PSP EBOOT 0x003d7e1c - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d7e1c(GenVtObj_3d_a_004c16f0 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c1828);
  gen_callee2_00360654(gt_u32_from_ptr(object));
  return;
}
