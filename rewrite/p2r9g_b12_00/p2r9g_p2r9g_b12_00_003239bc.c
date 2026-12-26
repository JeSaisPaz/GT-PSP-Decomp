/* GT PSP EBOOT 0x003239bc - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_003239bc(Arg0Object_582697 *value)
{
  s32 offset;
  u32 word;
  u8 *aux_ptr;
  u32 state;
  u32 delta;
  FUN_00323874(value, 0);
  offset = FUN_003238a0(value, value->u8_58, 1);
  word = 0;
  if (offset != 0)
  {
    offset = FUN_003238a0(value, 0, 2);
    word = 0;
    if (offset != 0)
    {
      offset = FUN_0032397c(value);
      word = 0;
      if (offset != 0)
      {
        state = value->u32_64;
        offset = FUN_003238a0(value, state, 8);
        word = 0;
        if (offset != 0)
        {
          offset = FUN_003238a0(value, state >> 8, 8);
          word = 0;
          if (offset != 0)
          {
            offset = FUN_003238a0(value, ~state, 8);
            word = 0;
            if (offset != 0)
            {
              offset = FUN_003238a0(value, (~state) >> 8, 8);
              word = 0;
              if ((offset != 0) && ((word = 1, state != 0)))
              {
                delta = 0;
                offset = value->s32_5c;
                while (1)
                {
                  aux_ptr = (u8 *) ((__INTPTR_TYPE__) (offset + delta));
                  delta = delta + 1;
                  offset = FUN_003238a0(value, *aux_ptr, 8);
                  word = 0;
                  if (offset == 0)
                    break;
                  if (state == delta)
                  {
                    return 1;
                  }
                  offset = value->s32_5c;
                }

              }
            }
          }
        }
      }
    }
  }
  return word;
}
