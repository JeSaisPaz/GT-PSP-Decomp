/* GT PSP EBOOT 0x003e51ec - leaf helper */
#include "gen_bulk2_3d_g.h"

void gen_3d_g_003e51ec(float fvalue, u32 value)
{
  GenFrame_003e51ec frame;
  /* f12 goes to the frame; a0 passes through (swc1 $f12,0(sp)) */
  frame.f_20[0] = fvalue;
  gen_callee3_00165d2c(value, frame.f_20, 0, 0, 0);
  return;
}
