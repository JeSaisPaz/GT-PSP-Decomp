/* GT PSP EBOOT 0x000075d8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_000075d8(GenObj_front_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b8dc0);
  gen_callee_00360654(gt_u32_from_ptr(object));
  return;
}
