/* GT PSP EBOOT 0x00069f90 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00069f90(GenObj_front_06_arg0_5a7016 *value, u32 value2)
{
  s32 state;
  s32 state2;
  state = gen_callee_6fce6e_000669a0(value, 6);
  if (state == 0)
  {
    gen_callee_3239f2_00066aa4(value, ((void *) GT_LOAD_P(void, value->f_70)) + 0x28);
  }
  state2 = gen_callee_6f36d2_00070be0(((void *) GT_LOAD_P(void, value->f_70)) + 0x28, value2);
  if (state2 == 0)
  {
    gen_callee_d97943_00066a0c(value, 6);
  }
  return (u8) (state2 != 0);
}
