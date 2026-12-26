/* GT PSP EBOOT 0x003e5464 - leaf helper */
#include "gen_bulk2_3d_g.h"

float gen_3d_g_003e5464(u32 value)
{
  GenFrame_003e5464 frame;
  gen_callee7_0016635c(value, 0, &frame.f_20, 0, frame.f_1c);
  return (frame.f_1c[0] * 0.5f) + frame.f_20;
}
