/* GT PSP EBOOT 0x003f3c30 - leaf helper */
#include "gen_bulk2_3d_j.h"

void *gen_3d_j_003f3c30(void *value, u32 value2)
{
  GenFrame_003f3c30 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
