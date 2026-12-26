/* GT PSP EBOOT 0x004058bc - leaf helper */
#include "gen_bulk2_3d_o.h"

void gen_3d_o_004058bc(GenObj_3d_o_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004caaa0);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
