/* GT PSP EBOOT 0x0032e65c - leaf helper */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_0032e65c(GenObj_2c_s_arg0_763bd4 *value)
{
  GenFrame_0032e65c frame;
  s32 state;
  u32 result;
  void *handle;
  u32 result2;
  state = gen_callee_0032e1c8();
  if (state != 0)
  {
    gen_callee_0032aeb8(gen_arrs32_00565110);
    state = gen_callee_00476e60();
    if ((-1) < state)
    {
      frame.f_2c = value->f_c;
      frame.f_28 = value->f_10;
      frame.f_30 = 0;
      frame.f_24 = (u32) value->f_14;
      result = gen_callee_0032a0b0();
      handle = gen_callee_00331214();
      gen_callee_003304e0(handle);
      gen_callee2_0032d918(&value->f_18);
      state = gen_callee_00476f18(0x2c00, 0x11, &frame.f_30);
      if (state < 0)
      {
        result2 = gen_callee_0032d8e4(0x2c00);
        value->f_18 = result2;
      }
      gen_callee_0033057c(handle);
      gen_callee_0032a0a4(result);
      if ((-1) < state)
      {
        value->f_4 = 0;
        state = gen_callee_00476ed0(gen_code_0032e3cc, value);
        if ((-1) < state)
        {
          gen_data_004dcc84 = state;
          return 1;
        }
        gen_callee_0032e3e4(&value->f_18);
      }
      gen_callee_00476e40();
    }
  }
  return 0;
}
