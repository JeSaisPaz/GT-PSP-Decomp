/* GT PSP EBOOT 0x00090b70 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00090b70(s32 value, s32 value2)
{
  u8 word;
  u32 offset;
  u32 state;
  u32 offset2;
  u32 offset3;
  u32 offset4;
  u32 offset5;
  offset = value2;
  offset5 = 0;
  if (value2 != 0)
  {
    offset = value2 - 1;
    if (offset != 0)
    {
      offset3 = 0;
      offset4 = 0;
      state = value2 - 2;
      do
      {
        word = offset < state;
        offset = state;
        while (1)
        {
          offset4 = offset4 + 1;
          offset5 = (offset5 - offset3) - ((u32) word);
          state = 1 << (offset4 & 0x1f);
          offset2 = state;
          offset3 = 0;
          if ((offset4 & 0x20) != 0)
          {
            offset2 = 0;
            offset3 = state;
          }
          if (offset5 < offset3)
            goto label_1;
          state = offset - offset2;
          if (offset5 != offset3)
            break;
          if (offset < offset2)
            goto label_1;
          word = offset < state;
          offset = state;
        }

      }
      while (1);
    }
  }
  offset4 = 0;
  label_1:
  value = value + 0x28;

  gen_callee_0c77e7_00318a60(value, 0, 0xffffffff, 0xffffffff, offset4);
  gen_callee_0c77e7_00318a60(value, 0, 0, 0, 1);
  gen_callee_0c77e7_00318a60(value, 0, offset, offset5, offset4);
  return;
}
