/* GT PSP EBOOT 0x001b201c - leaf helper */
#include "p2_b06_00.h"
s32 gen_p2_b06_00_001b201c(Arg0Object_b40b75 *value, u32 value2)
{
  u32 result;
  s32 state;
  state = 0;
  if (value->s32_124 != 0)
  {
    result = FUN_001a6c8c(value2);
    state = FUN_192f_001b1e10(value);
    if (state != 0)
    {
      FUN_0019f01c(result, state);
    }
  }
  return state;
}
