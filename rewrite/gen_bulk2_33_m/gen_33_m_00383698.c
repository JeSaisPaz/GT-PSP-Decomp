/* GT PSP EBOOT 0x00383698 - leaf helper */
#include "gen_bulk2_33_m.h"

void *gen_33_m_00383698(void *value, u32 value2)
{
  GenFrame_00383698 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
