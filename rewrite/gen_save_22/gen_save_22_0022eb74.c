/* GT PSP EBOOT 0x0022eb74 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022eb74(GenObj_save_22_arg0_50e9f6 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b4ac8);
  gen_callee_1d9f6d_0023f1f8(((void *) object) + 0x14);
  gen_callee_d05c9c_0022ea14(((void *) object) + 0x18, ((void *) object) + 0x14);
  object->f_42c = 0;
  return;
}
