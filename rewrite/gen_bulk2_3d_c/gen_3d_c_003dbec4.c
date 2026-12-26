/* GT PSP EBOOT 0x003dbec4 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dbec4(GenVtObj_3d_c_004c2780 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c2780);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
