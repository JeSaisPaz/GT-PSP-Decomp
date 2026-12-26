/* GT PSP EBOOT 0x0005aa5c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005aa5c(GenObj_front_04_arg0_4729f4 *object)
{
  s32 state;
  u32 word;
  u32 result;
  s64 state2;
  result = GT_LOAD_P(GenObj_front_04_GenObjNest_0005aa5c_1, object->f_0)->f_5ac;
  state = gen_callee_4d73c6_000db3cc(gt_ptr_from_u32(result));
  word = 1;
  if (state == 0)
  {
    state2 = gen_callee_1d17e9_000d6394(result);
    if ((state2 < 0x100000000) && ((((s32) (((u64) state2) >> 0x20)) != 0) || (((u32) state2) < 0x3a99)))
    {
      if (state2 < 1)
      {
        gen_callee_91486b_000d8718(result);
        word = 1;
      }
      else
      {
        gen_callee_1bd57e_0032a2b8(1000);
        word = 0;
      }
    }
    else
    {
      gen_callee_1bd57e_0032a2b8(10000);
      word = 0;
    }
  }
  return word;
}
