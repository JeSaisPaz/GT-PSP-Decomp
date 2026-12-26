/* GT PSP EBOOT 0x002eb9cc - leaf helper */
#include "gen_bulk2_2c_e.h"

float gen_2c_e_002eb9cc(u32 value, s32 value2)
{
  GenFrame_002eb9cc frame;
  s32 state;
  float fvalue;
  state = gen_callee2_002eb8e4(value, &frame.f_20, frame.f_1c);
  fvalue = 0.0f;
  if (state != 0)
  {
    fvalue = ((float) ((s32) (*((s16 *) (void *) ((u8 *) gen_arrs16_0053db74 + (((((frame.f_20 * 0x20) + frame.f_1c[0]) * 4) + value2) * 2)))))) * gen_data_004b215c;
  }
  return fvalue;
}
