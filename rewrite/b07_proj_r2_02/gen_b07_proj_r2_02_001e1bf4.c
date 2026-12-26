/* GT PSP EBOOT 0x001e1bf4 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e1bf4(Arg0Object_28285d *value, u32 value2)
{
  s32 state;
  s32 status;
  s32 offset;
  s32 mode;
  s32 delta;
  s32 flag;
  FUN_001fdc30(value, value2);
  state = FUN_00164c38(value);
  if ((state == 0) || (value->s32_19c < 0))
  {
    return;
  }
  FUN_003304e0(gen_arru8_004f175c);
  delta = value->s32_1c0;
  state = value->s32_1c4;
  if (delta <= state)
  {
    mode = value->s32_1bc;
    flag = -1;
    offset = value->s32_1b8;
    while (1)
    {
      if (offset <= mode)
      {
        status = value->s32_154;
        state = flag;
        while (1)
        {
          flag = state;
          if (((offset < status) && (delta < value->s32_158)) && ((flag = FUN_001e0de0(value, offset, delta), flag != value->s32_19c)))
          {
            flag = FUN_001e183c(value, flag);
            if (flag == 0)
            {
              mode = value->s32_1bc;
              flag = state;
            }
            else
            {
              FUN_001fdb7c(value, value2, flag);
              mode = value->s32_1bc;
              flag = state;
            }
          }
          offset = offset + 1;
          if (mode < offset)
            break;
          status = value->s32_154;
          state = flag;
        }

        state = value->s32_1c4;
      }
      delta = delta + 1;
      if (state < delta)
        break;
      offset = value->s32_1b8;
    }

    if ((((-1) < flag) && ((state = FUN_001e183c(value, flag), state != 0))) && ((value->s32_190 == 0) || (state != value->s32_190)))
    {
      FUN_001fdb7c(value, value2, state);
    }
  }
  FUN_0033057c(gen_arru8_004f175c);
  return;
}
