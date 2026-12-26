/* GT PSP EBOOT 0x003e534c - leaf helper */
#include "gen_bulk2_3d_g.h"

float gen_3d_g_003e534c(u32 value)
{
  GenFrame_003e534c frame;
  gen_callee3_0016635c(value, 0, frame.f_20, 0, 0);
  return GenBitsF32(frame.f_20[0]);
}
