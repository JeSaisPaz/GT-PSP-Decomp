/* GT PSP EBOOT 0x00222f3c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_save_22_00222f3c(GenObj_save_22_arg0_afd0ce *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s8 state;
  s32 state2;
  float fvalue;
  s32 state3;
  gen_callee_340e1e_003304e0(gt_u32_from_ptr(value));
  state = value->f_2c;
  if (state == '\0')
  {
    state2 = 0;
    if (value2 == '\0')
    {
      fvalue = (float) gen_callee_7317f3_00309678();
      state3 = (s32) GenMulF(GenMulF(fvalue, 100.0f), 10000.0f);
      if (999999 < state3)
      {
        state3 = 999999;
      }
      value->f_34 = state3;
    }
  }
  else
  {
    state2 = gen_callee_bdcaf0_003094b8();
    state2 = -state2;
    if ((state2 == 0) && ((state2 = -2, value->f_2d != '\0')))
    {
      state2 = 0;
    }
  }
  gen_callee_bdf83c_0033057c(value);
  if (value->f_28 != 0)
  {
    if (value2 == '\0')
    {
      if (state == '\0')
        goto label_1;
    }
    else
    {
      gen_callee_80102f_00309828();
    }
    gen_callee_f1e77b_00222ed8(value);
  }
  label_1:
  if (state2 == 0)
  {
    state2 = value->f_34;
  }

  return state2;
}
