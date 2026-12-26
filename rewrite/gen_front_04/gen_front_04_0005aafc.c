/* GT PSP EBOOT 0x0005aafc - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s64 gen_front_04_0005aafc(GenObj_front_04_arg0_a87fd1 *object, u32 value2)
{
  s32 state;
  u32 result;
  s64 state2;
  result = GT_LOAD_P(GenObj_front_04_GenObjNest_0005aafc_1, object->f_0)->f_5ac;
  gen_callee_9c4814_000d62f4(result, value2, 0xffffffff, 0xffffffff);
  while (1)
  {
    state = gen_callee_221b4a_000d63ec(result);
    if (state == 0)
    {
      return 1;
    }
    state2 = gen_callee_1d17e9_000d6394(result);
    state = gen_callee_fe5f67_00316844();
    if (state != 0)
      break;
    if (state2 < 1)
    {
      gen_callee_91486b_000d8718(result);
      return 0;
    }
    gen_callee_1bd57e_0032a2b8(1000);
  }

  return 1;
}
