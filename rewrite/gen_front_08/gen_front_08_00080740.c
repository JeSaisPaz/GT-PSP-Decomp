/* GT PSP EBOOT 0x00080740 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080740(GenObj_front_08_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  gen_callee_d555aa_00360654(gt_u32_from_ptr(object));
  return;
}
