/* GT PSP EBOOT 0x003e52f4 - leaf helper */
#include "gen_bulk2_3d_g.h"

float gen_3d_g_003e52f4(u32 value)
{
  GenFrame_003e52f4 frame;
  gen_callee_0016635c(value, 0, 0, 0, frame.f_20);
  return GenBitsF32(frame.f_20[0]);
}
