/* GT PSP EBOOT 0x0035f924 - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_0035f924(GenObj_33_g_arg0_fbe270 *value, s32 value2)
{
  GenFrame_0035f924 frame;
  u8 state;
  u8 state2;
  state = value->f_14;
  state2 = state & 7;
  if (state == 0xff)
  {
    value2 = 0;
  }
  else
  {
    if (state2 == 2)
    {
      gen_callee2_0035f6a0(state, value->f_8, value->f_c + (value2 * (-2)), frame.f_20);
      return frame.f_20[0];
    }
    if (state2 < 3)
    {
      value2 = value2 << 2;
      if ((state & 7) != 0)
      {
        label_1:
        gen_callee_00373b04();

      }
    }
    else
      if (state2 == 3)
    {
      value2 = value2 << 2;
    }
    else
    {
      value2 = value2 << 3;
      if (state2 != 4)
        goto label_1;
    }
  }
  gen_callee2_0035f6a0(state, value->f_8, value->f_c - value2, frame.f_20);
  return frame.f_20[0];
}
