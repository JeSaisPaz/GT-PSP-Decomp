/* GT PSP EBOOT 0x003e53a4 - leaf helper */
#include "gen_bulk2_3d_g.h"
#include "../include/gt_fpu.h"

float gen_3d_g_003e53a4(u32 value)
{
  GenFrame_003e53a4 frame;
  gen_callee_00166860(value, 0, frame.f_20);
  return gt_fpu_from_bits(frame.f_20[0]);
}
