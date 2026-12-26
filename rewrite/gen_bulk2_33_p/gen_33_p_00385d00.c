/* GT PSP EBOOT 0x00385d00 - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_00385d00(GenVtObj_33_p_004ba328 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ba300);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
