/* GT PSP EBOOT 0x003d69b8 - leaf helper */
#include "gen_hi_tail.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_hitail_003d69b8(GenVtObj_hitail_004c1678 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c1678);
  gen_callee_d555aa_00360654(gt_u32_from_ptr(object));
  return;
}
