/* GT PSP EBOOT 0x00318158 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00318158(void *value, u32 value2)
{
  u32 result;
  s32 state;
  u32 word;
  result = gen_callee_00317e38(value2);
  state = gen_callee_00318140(value, result);
  word = 0xffffffff;
  if (state != 0)
  {
    word = result;
  }
  return word;
}
