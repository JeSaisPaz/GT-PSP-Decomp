/* GT PSP EBOOT 0x002de714 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 fn_sgxsndnote_002de714(GenObj_2c_d_arg0_1952be *value)
{
  GenFrame_002de714 frame;
  s32 state;
  value->f_98_u32 = 0xffffffff;
  if (value->f_22 < 0)
  {
    if ((gen_data_004dbb3c & 1) != 0)
    {
      gen_callee_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d428, 0x73, gen_str_0048d438, value->f_8);
      return 0;
    }
  }
  else
  {
    state = gen_callee_002e29f4(0, value);
    if ((-1) < state)
    {
      gen_callee_002de668(value, state);
      frame.f_40 = value->f_18;
      frame.f_34 = (s32) value->f_22;
      frame.f_44 = value->f_14 & 0xffff;
      frame.f_48 = ((s32) value->f_14) >> 0x10;
      frame.f_50 = 2;
      frame.f_2c = 0xffffffff;
      frame.f_30 = 0x1000;
      frame.f_4c = 0;
      frame.f_3c = 0;
      frame.f_38 = 0;
      frame.f_28 = 0;
      frame.f_24 = 0;
      frame.f_20 = 0;
      gen_callee_002e45e8(state, &frame.f_50);
      value->f_98 = state;
      return 1;
    }
  }
  return 0;
}
