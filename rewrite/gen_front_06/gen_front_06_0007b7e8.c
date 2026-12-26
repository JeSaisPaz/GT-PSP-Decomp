/* GT PSP EBOOT 0x0007b7e8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007b7e8(GenObj_front_06_arg0_02f284 *value, u32 value2, u32 value3)
{
  s32 state;
  s32 state2;
  state = gen_callee_6fce6e_000669a0(value, 5);
  if (state == 0)
  {
    gen_callee_3239f2_00066aa4(value, ((void *) GT_LOAD_P(void, value->f_74)) + 0x50);
  }
  state2 = gen_callee_0a804c_0006b874(((void *) GT_LOAD_P(void, value->f_74)) + 0x50, value2, value3);
  if (state2 == 0)
  {
    gen_callee_d97943_00066a0c(value, 5);
  }
  return (u8) (state2 != 0);
}
