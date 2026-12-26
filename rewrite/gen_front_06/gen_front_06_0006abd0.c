/* GT PSP EBOOT 0x0006abd0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006abd0(GenObj_front_06_arg0_614ee0 *value)
{
  s32 state;
  void *cursor;
  state = gen_callee_6fce6e_000669a0(value, 5);
  cursor = GT_LOAD_P(GenObj_front_06_GenObjNest_0006abd0_1, value->f_70);
  if (state != 0)
  {
    gen_callee_7dfec3_0006b884(cursor + 100);
    gen_callee_d97943_00066a0c(value, 5);
    cursor = GT_LOAD_P(GenObj_front_06_GenObjNest_0006abd0_1, value->f_70);
  }
  gen_callee_7a578f_0006f194(cursor, 0, 0);
  gen_callee_1b3e74_0006f0b0(GT_LOAD_P(GenObj_front_06_GenObjNest_0006abd0_1, value->f_70), 0, 0);
  gen_callee_5f9f3f_0006f260(GT_LOAD_P(GenObj_front_06_GenObjNest_0006abd0_1, value->f_70), 0, 0);
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006abd0_1, value->f_70)->f_7c = 0;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006abd0_1, value->f_70)->f_140 = 0;
  return;
}
