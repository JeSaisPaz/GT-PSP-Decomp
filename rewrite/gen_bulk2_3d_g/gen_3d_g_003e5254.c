/* GT PSP EBOOT 0x003e5254 - leaf helper */
#include "gen_bulk2_3d_g.h"

float gen_3d_g_003e5254(u32 value)
{
  GenFrame_003e5254 frame;
  gen_callee2_00165b98(value, 0, frame.f_20, 0, 0);
  return GenBitsF32(frame.f_20[0]);
}
