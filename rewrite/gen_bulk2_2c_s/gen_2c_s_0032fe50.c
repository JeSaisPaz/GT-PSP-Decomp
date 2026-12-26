/* GT PSP EBOOT 0x0032fe50 - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_0032fe50(u32 value, u32 value2, u32 value3)
{
  s32 state;
  s32 state2;
  s32 state3;
  s64 state4;
  s64 state5;
  state4 = gen_callee_0032fb30(value, 0, 1); /* SEEK_CUR */
  state2 = (s32) state4;
  if ((-1) < state4)
  {
    do
    {
      state = gen_callee_00329de8();
      state2 = gen_callee_0032fd3c(value, value2, value3);
      state3 = gen_callee_00329de8();
      if (state2 < 0)
      {
        return state2;
      }
      if ((state == state3) && ((state = gen_callee2_00329e00(value), state == 0)))
        goto label_1;
      state5 = gen_callee_0032fb30(value, state4, 0); /* SEEK_SET back */
      state2 = (s32) state5;
      if (state5 < 0)
        goto label_1;
    }
    while (state4 == state5);
    state2 = -0x7ffdfed0;
  }
  label_1:
  return state2;

}
