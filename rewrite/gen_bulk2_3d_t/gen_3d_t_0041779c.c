/* GT PSP EBOOT 0x0041779c - leaf helper */
#include "gen_bulk2_3d_t.h"

void gen_3d_t_0041779c(GenVtObj_3d_t_004cde98 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cde98);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
