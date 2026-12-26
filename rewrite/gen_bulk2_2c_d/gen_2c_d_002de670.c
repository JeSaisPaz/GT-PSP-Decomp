/* GT PSP EBOOT 0x002de670 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002de670(GenObj_2c_d_arg0_8dfb91 *value)
{
  GenFrame_002de670 frame;
  s32 state;
  value->f_98_u32 = 0xffffffff;
  state = gen_callee_002e29f4(0, value);
  if ((-1) < state)
  {
    gen_callee_002de668(value, state);
    frame.f_48 = (s32) value->f_12;
    frame.f_44 = value->f_14;
    frame.f_50 = 1;
    frame.f_3c = 0xffffffff;
    frame.f_40 = 0x1000;
    frame.f_4c = 0;
    frame.f_38 = 0;
    frame.f_34 = 0;
    frame.f_30 = 0;
    gen_callee_002e45e8(state, &frame.f_50);
    value->f_98 = state;
  }
  return (u8) ((-1) < state);
}
