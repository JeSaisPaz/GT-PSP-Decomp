/* GT PSP EBOOT 0x00317a7c - leaf helper */
#include "gen_bulk2_2c_m.h"

void *gen_2c_m_00317a7c(u32 value)
{
  GenFrame_00317a7c frame;
  frame.f_20 = 0;
  frame.f_1c = 0;
  return gen_callee_00317a54(&frame.f_20, value);
}
