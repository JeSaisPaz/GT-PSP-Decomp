/* GT PSP EBOOT 0x0021d50c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021d50c(GenObj_save_21_arg0_0ede8a *object)
{
  gen_callee_2c3490_00272acc(object);
  object->f_1c = GenBitsF32((u32) 0x3f800000);
  GT_STORE_P(object->f_0 , gen_tbl_004cc808);
  object->f_14 = 0;
  object->f_18 = 0;
  return;
}
