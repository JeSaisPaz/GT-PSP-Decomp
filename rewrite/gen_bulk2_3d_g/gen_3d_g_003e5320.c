/* GT PSP EBOOT 0x003e5320 - leaf helper */
#include "gen_bulk2_3d_g.h"

float gen_3d_g_003e5320(u32 value)
{
  GenFrame_003e5320 frame;
  gen_callee2_0016635c(value, 0, 0, frame.f_20, 0);
  return GenBitsF32(frame.f_20[0]);
}
