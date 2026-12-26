/* GT PSP EBOOT 0x002f67e8 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f67e8(s32 value, u8 value2, u32 value3, u32 value4)
{
  s32 offset;
  s32 state;
  offset = 0;
  do
  {
    state = offset + 1;
    offset = gen_callee_0034ed50(value + 0x2c, offset, value4, value2, value3);
    if (offset == 0)
    {
      return 0;
    }
    offset = state;
  }
  while (state != 6);
  return 1;
}
