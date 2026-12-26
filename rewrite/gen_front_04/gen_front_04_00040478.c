/* GT PSP EBOOT 0x00040478 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00040478(GenObj_front_04_arg0_4a6a3e *object, u32 value2)
{
  u32 result;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b9898);
  result = gen_callee_be4eff_0035e344(0x88);
  gen_callee_780c37_000d0508(result, value2);
  object->f_14 = result;
  if ((gen_u8_00571190 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571190), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571198 , gen_tbl_004bac08);
    gen_callee_a3228d_00360494(gen_arru8_00571190);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00571198);
  return;
}
