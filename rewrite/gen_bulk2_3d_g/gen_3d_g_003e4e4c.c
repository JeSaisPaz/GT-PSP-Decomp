/* GT PSP EBOOT 0x003e4e4c - leaf helper */
#include "gen_bulk2_3d_g.h"
#include "../include/gt_fpu.h"

void gen_3d_g_003e4e4c(float value_f, u32 value2)
{
  u32 value = gt_fpu_bits(value_f);
  GenFrame_003e4e4c frame;
  frame.f_20[0] = value;
  gen_callee_00162e24(value2, 0, frame.f_20);
  return;
}
