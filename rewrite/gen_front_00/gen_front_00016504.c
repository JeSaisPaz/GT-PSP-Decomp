/* GT PSP EBOOT 0x00016504 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00016504(GenObj_front_arg0_4a6a3e *object)
{
  s32 offset;
  s32 state;
  gen_callee2_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ba1f0);
  offset = gen_callee2_0035e344(0x39e4);
  gen_callee_00385cd4(offset + 4);
  object->f_14 = offset;
  if ((gen_u8_00571118 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571118), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571120 , gen_tbl_004ba310);
    gen_callee_00360494(gen_arru8_00571118);
  }
  GT_STORE_P(object->f_18 , gen_arru8_00571120);
  return;
}
