/* GT PSP EBOOT 0x003e54e4 - leaf helper */
#include "gen_bulk2_3d_g.h"

void gen_3d_g_003e54e4(float fvalue, u32 value)
{
  GenFrame_003e54e4 frame;
  /* f12 goes to the frame; a0 passes through (swc1 $f12,0(sp)) */
  frame.f_20[0] = fvalue;
  gen_callee_001669c4(value, 0, frame.f_20, 0, 0);
  return;
}
