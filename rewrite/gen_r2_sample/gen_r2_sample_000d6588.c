/* GT PSP EBOOT 0x000d6588 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_000d6588(GenObj_r2_sample_GenObjNest_000d6588_1 *value, s32 value2)
{
  s32 state;
  u32 result;
  if (((value2 < 0) || ((state = gen_callee_000d5f80(value), state <= value2))) || (value->f_14c == 0))
  {
    return 0;
  }
  result = gen_callee_000f4d58(value->f_14c, value2);
  return result;
}
