/* GT PSP EBOOT 0x0038edb0 - leaf helper */
#include "p2r5_b14_00.h"
void p2r5_p2r5_b14_00_0038edb0(Arg0Object_cd63f9 *object, u32 *object2)
{
  Frame_0038edb0 frame;
  u32 word;
  s32 offset;
  u32 *cursor;
  offset = ((u8 *) object2) - ((u8 *) object);
  if (1 < (offset >> 3))
  {
    cursor = (u32 *) (((u8 *) object2) + (-4));
    do
    {
      offset = offset + (-8);
      frame.slot_2c = *cursor;
      frame.slot_30 = cursor[-1];
      word = object->u32_4;
      object2[-2] = object->u32_0;
      object2[-1] = word;
      FUN_2a7b_0038e850(object, 0, offset >> 3, &frame.slot_30);
      cursor = (u32 *) (((u8 *) cursor) + (-8));
      object2 = (u32 *) (((u8 *) object2) + (-8));
    }
    while (1 < (offset >> 3));
  }
  return;
}
