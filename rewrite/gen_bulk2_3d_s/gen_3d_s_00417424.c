/* GT PSP EBOOT 0x00417424 - leaf helper */
#include "gen_bulk2_3d_s.h"

void gen_3d_s_00417424(GenVtObj_3d_s_004cde18 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cde48);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
