/* GT PSP EBOOT 0x001c92c8 - leaf helper */
#include "b07_proj_r2_00.h"
s32 gen_b07_proj_r2_00_001c92c8(Arg0Object_745b6c *value, u32 value2, Arg2Object_82677e *value3)
{
  s32 state;
  u32 result;
  (void) value2;
  state = fn_str_onkeyrelease_0016afac(value, value2, value3);
  if (state == 0)
  {
    result = value3->u32_28;
    state = FUN_001c9228(value, result);
    if ((state == 0) && ((state = FUN_001c8960(value, result), state == 0)))
    {
      return 0;
    }
    state = 1;
    value->u32_1a8 = value->u32_198;
  }
  return state;
}
