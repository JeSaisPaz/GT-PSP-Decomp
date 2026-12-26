/* GT PSP EBOOT 0x003181a4 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_003181a4(void *value, u32 value2)
{
  u32 result;
  s32 state;
  result = gen_callee_00317e40(value2);
  state = gen_callee_00318140(value, result);
  if (state == 0)
  {
    result = gen_callee_00318158(value, value2);
    return result;
  }
  return result;
}
