/* GT PSP EBOOT 0x0005ac98 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005ac98(GenObj_front_04_arg0_679f38 *object, u32 value2)
{
  s32 state;
  u32 result;
  result = GT_LOAD_P(GenObj_front_04_GenObjNest_0005ac98_1, object->f_0)->f_5ac;
  gen_callee_cd9d26_000d60bc(gt_ptr_from_u32(result));
  state = gen_callee_060339_000da700(result, value2);
  if (state != 0)
  {
    gen_callee_baaffc_000a00b0(state);
  }
  gen_callee_a22138_000d657c(result, value2);
  return;
}
