/* GT PSP EBOOT 0x002eb958 - leaf helper */
#include "gen_bulk2_2c_e.h"

float gen_2c_e_002eb958(u32 value)
{
  GenFrame_002eb958 frame;
  s32 state;
  float fvalue;
  state = gen_callee_002eb8e4(value, &frame.f_20, frame.f_1c);
  fvalue = 0.0f;
  if ((state != 0) && (frame.f_20 == 1))
  {
    state = gen_callee_003802ac(frame.f_1c[0]);
    fvalue = ((float) (state >> 0x10)) * gen_data_004b2158;
  }
  return fvalue;
}
