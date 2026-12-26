/* GT PSP EBOOT 0x003e5510 - leaf helper */
#include "gen_bulk2_3d_g.h"

void gen_3d_g_003e5510(float fvalue, u32 value)
{
  GenFrame_003e5510 frame;
  /* f12 goes to the frame; a0 passes through (swc1 $f12,0(sp)) */
  frame.f_20[0] = fvalue;
  gen_callee2_001669c4(value, frame.f_20, 0, 0, 0);
  return;
}
