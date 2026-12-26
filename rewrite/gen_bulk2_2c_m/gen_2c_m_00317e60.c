/* GT PSP EBOOT 0x00317e60 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00317e60(void *value, u32 value2)
{
  u32 result;
  s32 state;
  u32 word;
  result = gen_callee_00317e58(value2);
  state = gen_callee_00317aa4(value, result);
  word = 0xffffffff;
  if (state != 0)
  {
    word = result;
  }
  return word;
}
