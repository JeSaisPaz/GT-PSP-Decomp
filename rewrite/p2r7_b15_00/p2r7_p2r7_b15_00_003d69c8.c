/* GT PSP EBOOT 0x003d69c8 - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003d69c8(Arg0Object_cd63f9 *object, u32 *object2)
{
  u8 *object_bytes = (u8 *) object;
  Frame_003d69c8 frame;
  s32 offset;
  u32 word;
  u32 value;
  s32 delta;
  u32 *cursor;
  delta = ((u8 *) object2) - object_bytes;
  if (0xf < delta)
  {
    offset = (object_bytes - ((u8 *) object2)) + (delta * 2);
    word = object->u32_0;
    cursor = (u32 *) (((u8 *) object2) + (-4));
    while (1)
    {
      delta = delta + (-8);
      value = object->u32_4;
      frame.slot_30 = cursor[-1];
      frame.slot_2c = *cursor;
      object2[-2] = word;
      object2[-1] = value;
      offset = offset + (-8);
      FUN_003d687c(object, 0, delta >> 3, &frame.slot_30, cursor);
      if (offset < 0x10)
        break;
      word = object->u32_0;
      cursor = (u32 *) (((u8 *) cursor) + (-8));
      object2 = (u32 *) (((u8 *) object2) + (-8));
    }

  }
  return;
}
