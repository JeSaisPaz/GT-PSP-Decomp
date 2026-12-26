/* GT PSP EBOOT 0x00081e48 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00081e48(GenObj_front_08_arg0_0adeba *object)
{
  s32 state;
  GT_STORE_P(object->f_0 , gen_tbl_004bd6e8);
  gen_callee_7ef4c0_0008198c(object);
  state = object->f_c;
  if (state != 0)
  {
    gen_callee_441f3e_00081cec(state);
    gen_callee_943b78_00360654(state);
  }
  object->f_c = 0;
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  gen_callee_b738e8_00360654(object);
  return;
}
