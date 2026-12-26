/* GT PSP EBOOT 0x004176c0 - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_004176c0(GenVtObj_3d_s_004cde18 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cde98);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
