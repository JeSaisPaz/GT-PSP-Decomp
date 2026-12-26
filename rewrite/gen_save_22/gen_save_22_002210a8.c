/* GT PSP EBOOT 0x002210a8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_002210a8(GenObj_save_22_arg0_4a6a3e *object)
{
  u32 result;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cc6f8);
  result = gen_callee_be4eff_0035e344(0x8c);
  gen_callee_a7e5de_00220d04(result);
  object->f_14 = result;
  if ((gen_u8_00573138 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573138), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573140 , gen_tbl_004ccde8);
    gen_callee_a3228d_00360494(gen_arru8_00573138);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00573140);
  return;
}
