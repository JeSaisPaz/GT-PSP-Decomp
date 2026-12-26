/* GT PSP EBOOT 0x002f40bc - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002f40bc(Arg0Object_9a976a *value, s32 value2, Arg2Object_2913ea *value3)
{
  Frame_002f40bc frame;
  s32 offset;
  u32 state;
  s32 delta;
  s32 distance;
  if (value3 != 0)
  {
    frame.slot_30[0] = value->u32_64;
    FUN_002f40a8(frame.slot_30, value3);
    state = (u32) value->u16_10;
    if (state != 0)
    {
      distance = 0;
      delta = 0;
      offset = value->s32_30;
      while (1)
      {
        distance = distance + 1;
        offset = *((s32 *) ((__INTPTR_TYPE__) ((((value2 * 4) + offset) + delta) + 0x20)));
        delta = delta + 0x30;
        if ((-1) < offset)
        {
          FUN_002f2474(frame.slot_30, offset, GT_LOAD_P(s32, value3->ptr_4));
          state = (u32) value->u16_10;
        }
        if (((s32) state) <= distance)
          break;
        offset = value->s32_30;
      }

    }
  }
  return;
}
