/* GT PSP EBOOT 0x0009cff4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009cff4(GenObj_front_08_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004be7c0);
  gen_callee_d555aa_00360654(gt_u32_from_ptr(object));
  return;
}
