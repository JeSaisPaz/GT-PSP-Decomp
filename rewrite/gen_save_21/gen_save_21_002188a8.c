/* GT PSP EBOOT 0x002188a8 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_002188a8(GenObj_save_21_arg0_4a6a3e *object)
{
  u32 result;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ccb38);
  result = gen_callee_be4eff_0035e344(1);
  object->f_14 = result;
  if ((gen_u8_00573118 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573118), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573120 , gen_tbl_004ccd88);
    gen_callee_a3228d_00360494(gen_arru8_00573118);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00573120);
  return;
}
