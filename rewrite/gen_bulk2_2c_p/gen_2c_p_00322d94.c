/* GT PSP EBOOT 0x00322d94 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00322d94(s32 *object, s32 value2)
{
  s32 state;
  u32 result;
  s32 *handle;
  s32 offset;
  result = 0xffffffff;
  if (0 < value2)
  {
    state = *object;
    handle = object;
    offset = 0;
    while (1)
    {
      handle = handle + 4;
      if (state != 0)
      {
        result = gen_callee_00322d0c(object, result, offset);
      }
      if (value2 == (offset + 1))
        break;
      state = *handle;
      offset = offset + 1;
    }

  }
  return result;
}
