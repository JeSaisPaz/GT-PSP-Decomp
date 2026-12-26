/* GT PSP EBOOT 0x003e5618 - leaf helper */
#include "gen_bulk2_3d_g.h"

void gen_3d_g_003e5618(float fvalue, u32 value2)
{
  GenFrame_003e5618 frame;
  frame.f_20[0] = fvalue;
  gen_callee10_0016635c(value2, 0, 0, frame.f_30, 0);
  frame.f_20[0] = (frame.f_30[0] * (-0.5f)) + frame.f_20[0];
  gen_callee6_001669c4(value2, frame.f_20, 0, 0, 0);
  return;
}
