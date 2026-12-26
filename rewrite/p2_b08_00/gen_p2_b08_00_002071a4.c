/* GT PSP EBOOT 0x002071a4 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_002071a4(Arg0Object_31e67e *object, Arg0Object_31e67e *object2)
{
  u32 word;
  s32 state;
  s32 offset;
  s32 delta;
  s32 status;
  s32 distance;
  offset = object->s32_0;
  delta = object2->s32_0;
  status = (object->s32_4 - offset) >> 5;
  word = 0;
  if ((status == ((object2->s32_4 - delta) >> 5)) && ((word = 1, 0 < status)))
  {
    distance = 0;
    do
    {
      state = FUN_00207180(gt_ptr_from_u32(offset),gt_ptr_from_u32(delta));
      distance = distance + 1;
      if (state != 0)
      {
        return 0;
      }
      offset = offset + 0x20;
      delta = delta + 0x20;
    }
    while (status != distance);
    word = 1;
  }
  return word;
}
