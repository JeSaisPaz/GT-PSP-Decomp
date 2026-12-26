/* GT PSP EBOOT 0x003a2544 - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003a2544(GenObj_38_retry_arg0_59b1b6 *value, u32 value2)
{
  s32 state;
  u32 result;
  s32 state2;
  s32 state3;
  state = gen_callee_2d5f61_00080d6c(GT_LOAD_P(GenObj_38_retry_GenObjNest_003a2544_1, value->f_8), value->f_1c);
  if (state == 0)
  {
    return;
  }
  gen_callee_219165_003529a0();
  gen_callee_5999a8_003526bc(GT_LOAD_P(GenObj_38_retry_GenObjNest_003a2544_1, value->f_8));
  state2 = (s32) GT_LOAD_P(GenObj_38_retry_GenObjNest_003a2544_1, value->f_8)->f_9a;
  if ((state2 < 1) || ((state3 = gen_callee_d9d935_003503b4(state2, ((void *) GT_LOAD_P(GenObj_38_retry_GenObjNest_003a2544_1, value->f_8)) + 0x9c), state3 != 0)))
  {
    result = gen_callee_5f9ed0_00080b1c(value2);
    value->f_18 = result;
    result = value->f_1c;
    gen_callee_0e3313_00080bd8(value->f_c, result);
    gen_callee_4aec4c_002f6170(value->f_10, result, value->f_14, value->f_18);
  }
  gen_callee_68b778_00352940();
  return;
}
