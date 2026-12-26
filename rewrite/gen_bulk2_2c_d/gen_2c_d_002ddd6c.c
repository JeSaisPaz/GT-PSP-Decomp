/* GT PSP EBOOT 0x002ddd6c - leaf helper */
#include "gen_bulk2_2c_d.h"

s32 gen_2c_d_002ddd6c(u32 value, s32 value2, u32 value3, u8 *value4, s32 value5, s32 value6, s32 value7, u32 *object8)
{
  GenFrame_002ddd6c frame;
  s32 offset;
  s32 state;
  s32 *cursor;
  s32 offset2;
  s32 state2;
  s32 offset3;
  frame.f_4c = value2;
  if ((value2 == 0) && (value3 == 0))
  {
    frame.f_4c = -1;
    value3 = 0xffffffff;
  }
  offset3 = 0;
  if (0 < value7)
  {
    do
    {
      state2 = value7 - offset3;
      offset = state2;
      if (((-1) < ((s32) value3)) && ((offset = value3 - value6, state2 < offset)))
      {
        offset = state2;
      }
      state2 = value6 + offset;
      if (((value4 != 0) && (0 < offset)) && ((offset2 = 0, 0 < value5)))
      {
        cursor = (void *) (value4 + 4);
        state = *cursor;
        while (1)
        {
          cursor = cursor + 3;
          if ((value6 <= state) && (state < state2))
          {
            gen_callee_002dccd8(value, offset2);
          }
          offset2 = offset2 + 1;
          if (value5 <= offset2)
            break;
          state = *cursor;
        }

      }
      value6 = state2;
      if (((((~value3) >> 0x1f) & ((state2 < ((s32) value3)) ^ 1)) != 0) && ((value6 = frame.f_4c, object8 != 0)))
      {
        *object8 = (*object8) | 0x100;
      }
      offset3 = offset3 + offset;
    }
    while (offset3 < value7);
  }
  return value6;
}
