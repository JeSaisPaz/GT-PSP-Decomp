/* GT PSP EBOOT 0x003e54a4 - leaf helper */
#include "gen_bulk2_3d_g.h"

float gen_3d_g_003e54a4(u32 value)
{
  GenFrame_003e54a4 frame;
  gen_callee8_0016635c(value, &frame.f_20, 0, frame.f_1c, 0);
  return (frame.f_1c[0] * 0.5f) + frame.f_20;
}
