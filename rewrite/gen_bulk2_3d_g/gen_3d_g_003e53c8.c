/* GT PSP EBOOT 0x003e53c8 - leaf helper */
#include "gen_bulk2_3d_g.h"
#include "../include/gt_fpu.h"

float gen_3d_g_003e53c8(u32 value)
{
  GenFrame_003e53c8 frame;
  gen_callee2_00166860(value, frame.f_20, 0);
  return gt_fpu_from_bits(frame.f_20[0]);
}
