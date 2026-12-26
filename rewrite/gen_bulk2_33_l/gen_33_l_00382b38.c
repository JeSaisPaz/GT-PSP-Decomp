/* GT PSP EBOOT 0x00382b38 - leaf helper */
#include "gen_bulk2_33_l.h"

void *gen_33_l_00382b38(void *value, u32 value2)
{
  GenFrame_00382b38 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
