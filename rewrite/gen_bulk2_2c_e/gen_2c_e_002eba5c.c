/* GT PSP EBOOT 0x002eba5c - leaf helper */
#include "gen_bulk2_2c_e.h"

float gen_2c_e_002eba5c(u32 value)
{
  GenFrame_002eba5c frame;
  s32 state;
  float fvalue;
  state = gen_callee2_002eb8e4(value, &frame.f_20, frame.f_1c);
  fvalue = 0.0f;
  if (state != 0)
  {
    fvalue = ((float) ((s32) (*((s16 *) (void *) ((u8 *) gen_arrs16_0053de74 + (((frame.f_20 * 0x20) + frame.f_1c[0]) * 2)))))) * gen_data_004b2160;
  }
  return fvalue;
}
