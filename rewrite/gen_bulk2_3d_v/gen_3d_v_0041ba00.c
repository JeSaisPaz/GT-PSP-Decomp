/* GT PSP EBOOT 0x0041ba00 - leaf helper */
#include "gen_bulk2_3d_v.h"

void *gen_3d_v_0041ba00(void *value, u32 value2)
{
  GenFrame_0041ba00 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
