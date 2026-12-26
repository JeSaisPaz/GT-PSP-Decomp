/* GT PSP EBOOT 0x0008254c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008254c(GenObj_front_08_arg0_541201 *value, GenObj_front_08_arg1_158ab5 *object2)
{
  s32 state;
  s32 state2;
  s32 state3;
  state3 = value->f_8;
  state2 = value->f_4;
  state = GT_LOAD_FN(GenVfn_0008254c_1, GT_LOAD_P(GenVt_0008254c_object2, object2->f_0)->f_24)(object2, object2);
  if (((state3 == 0) || (state2 == 0)) || (state == 0))
  {
    return;
  }
  gen_callee_60f23f_0008219c(value->f_c, state, state3, state2);
  return;
}
