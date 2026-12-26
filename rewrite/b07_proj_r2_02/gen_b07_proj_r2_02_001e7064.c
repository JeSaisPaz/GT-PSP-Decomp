/* GT PSP EBOOT 0x001e7064 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e7064(Arg0Object_f7ee43 *value, u32 value2)
{
  s32 state;
  s32 status;
  s32 mode;
  s32 offset;
  s32 delta;
  FUN_70d5_001fcab0(value, value2);
  state = FUN_00164c38(value);
  if ((state == 0) || (value->s32_19c < 0))
  {
    return;
  }
  FUN_003304e0(gen_arru8_004f175c);
  fn_str_mscriptevent_7837_001e61c0(value, value2);
  delta = value->s32_1c0;
  state = value->s32_1c4;
  if (delta <= state)
  {
    mode = value->s32_1bc;
    offset = value->s32_1b8;
    while (1)
    {
      if (offset <= mode)
      {
        state = value->s32_154;
        while (1)
        {
          if ((offset < state) && (delta < value->s32_158))
          {
            mode = FUN_001e0de0(value, offset, delta);
            state = FUN_001e183c(value, mode);
            if ((state != 0) && ((value->s32_15c == 0) || (state != value->s32_15c)))
            {
              FUN_001fc9cc(value, value2, state);
            }
            status = FUN_73c9_00165330(value);
            if (status == 0)
            {
              mode = value->s32_1bc;
            }
            else
              if (mode == value->s32_19c)
            {
              if (value->s32_1d8 == 0)
              {
                mode = value->s32_1bc;
              }
              else
                if ((value->u32_e0 & 0x1000000) == 0)
              {
                if (value->s32_190 != 0)
                {
                  state = value->s32_190;
                }
                if (state == 0)
                {
                  mode = value->s32_1bc;
                }
                else
                {
                  mode = FUN_6e44_00164c84(state);
                  if (mode == 0)
                  {
                    mode = value->s32_1bc;
                  }
                  else
                  {
                    FUN_001abf3c(value2, state);
                    mode = value->s32_1bc;
                  }
                }
              }
              else
              {
                mode = value->s32_1bc;
              }
              value->u32_1d8 = 0;
            }
            else
            {
              mode = value->s32_1bc;
            }
          }
          offset = offset + 1;
          if (mode < offset)
            break;
          state = value->s32_154;
        }

        state = value->s32_1c4;
      }
      delta = delta + 1;
      if (state < delta)
        break;
      offset = value->s32_1b8;
    }

  }
  FUN_0033057c(gen_arru8_004f175c);
  return;
}
