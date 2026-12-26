/* GT PSP EBOOT 0x003582a0 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_003582a0(GenVtObj_33_retry_004d6e40 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6e78);
  gen_callee_d555aa_00360654(gt_u32_from_ptr(object));
  return;
}
