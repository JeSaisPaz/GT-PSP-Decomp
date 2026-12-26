/* GT PSP EBOOT 0x001cbab8 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001cbab8(Arg0Object_856252 *value, s32 value2)
{
  u32 word;
  s32 state;
  s32 offset;
  s32 delta;
  delta = 0;
  state = value->s32_198;
  offset = state;
  if (0 < value2)
  {
    word = value->u32_14c;
    while (1)
    {
      while (1)
      {
        offset = offset + 1;
        if ((word & 4) == 0)
        {
          state = FUN_001ca124(value);
          if (offset == state)
          {
            offset = 0;
            if ((value->u32_14c & 2) == 0)
            {
              offset = FUN_001ca124(value);
              state = value->s32_198;
              offset = offset + (-1);
              goto label_1;
            }
            state = value->s32_198;
          }
          else
          {
            state = value->s32_198;
          }
          if (offset == state)
          {
            return (u8) (0);
          }
        }
        state = FUN_001cb084(value, offset);
        if ((state == 0) || ((state = FUN_001cb978(value, offset), state != 0)))
          break;
        word = value->u32_14c;
      }

      delta = delta + 1;
      if (value2 == delta)
        break;
      word = value->u32_14c;
    }

    state = value->s32_198;
  }
  label_1:
  if (offset != state)
  {
    FUN_001ca914(value, offset);
  }

  return (u8) (offset != state);
}
