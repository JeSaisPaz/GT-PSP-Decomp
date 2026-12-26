/* GT PSP EBOOT 0x00317a54 - leaf helper */
#include "gen_bulk2_2c_m.h"

void *gen_2c_m_00317a54(void *value, u32 value2)
{
  GenFrame_00317a54 frame;
  frame.f_20 = 0;
  frame.f_1c = 0;
  return gen_callee2_0032a7dc(value, &frame.f_20, value2);
}
