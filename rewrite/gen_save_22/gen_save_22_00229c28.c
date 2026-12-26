/* GT PSP EBOOT 0x00229c28 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00229c28(GenObj_save_22_arg0_4a6a3e *object, u32 value2)
{
  u32 result;
  s32 state;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ba6a0);
  result = gen_callee_be4eff_0035e344(0x28);
  gen_callee_7987c9_003060cc(result, value2);
  object->f_14 = result;
  if ((gen_u8_00573148 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573148), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573150 , gen_tbl_004cde00);
    gen_callee_a3228d_00360494(gen_arru8_00573148);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00573150);
  return;
}
