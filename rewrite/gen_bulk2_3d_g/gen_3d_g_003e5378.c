/* GT PSP EBOOT 0x003e5378 - leaf helper */
#include "gen_bulk2_3d_g.h"

float gen_3d_g_003e5378(u32 value)
{
  GenFrame_003e5378 frame;
  gen_callee4_0016635c(value, frame.f_20, 0, 0, 0);
  return GenBitsF32(frame.f_20[0]);
}
