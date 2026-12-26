/* GT PSP EBOOT 0x0032e138 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032e138(u32 value, GenObj_2c_r_arg1_ac4b00 *object2)
{
  GenFrame_0032e138 frame;
  s32 state;
  (void) value;
  state = gen_callee_00476f10(&frame.f_b0);
  if ((-1) < state)
  {
    object2->f_4 = frame.f_ac;
    object2->f_c = frame.f_24;
    object2->f_8 = frame.f_a8;
    object2->f_11 = frame.f_1f;
    object2->f_0 = frame.f_b0;
    object2->f_10 = frame.f_20;
  }
  return (u8) ((-1) < state);
}
