/* GT PSP EBOOT 0x0020df30 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020df30(Arg0Object_687044 *value)
{
  u32 result;
  s32 state;
  if (value->u8_1e == '\0')
  {
    result = 0;
    if (value->s8_1c == '\0')
    {
      state = value->s32_18 + 1;
      value->s32_18 = state;
      if (value->s32_14 <= state)
      {
        if (value->u8_1d == '\0')
        {
          result = 1;
          value->s32_18 = value->s32_14 + (-1);
        }
        else
        {
          value->u32_18 = 0;
        }
      }
    }
  }
  else
  {
    result = FUN_0020df28();
  }
  return result;
}
