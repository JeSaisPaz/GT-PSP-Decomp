/* GT PSP EBOOT 0x00317900 - leaf helper */
#include "gen_bulk2_2c_m.h"

void *gen_2c_m_00317900(u32 value, u32 value2)
{
  GenFrame_00317900 frame;
  frame.f_20 = 0;
  frame.f_1c = 0;
  return gen_callee_0032a7dc(&frame.f_20, value, value2);
}
