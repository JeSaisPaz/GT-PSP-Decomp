/* GT PSP EBOOT 0x004205c0 - leaf helper */
#include "gen_bulk2_3d_w.h"

void *gen_3d_w_004205c0(void *value, u32 value2)
{
  GenFrame_004205c0 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
