/* GT PSP EBOOT 0x003e553c - leaf helper */
#include "gen_bulk2_3d_g.h"
#include "../include/gt_fpu.h"

void gen_3d_g_003e553c(u32 value, GenObj_3d_g_arg1_0e669a *object2)
{
  GenFrame_003e553c frame;
  frame.f_1c[0] = gt_fpu_bits(object2->f_0);
  frame.f_20 = object2->f_4;
  gen_callee3_001669c4(value, 0, 0, frame.f_1c, &frame.f_20);
  return;
}
