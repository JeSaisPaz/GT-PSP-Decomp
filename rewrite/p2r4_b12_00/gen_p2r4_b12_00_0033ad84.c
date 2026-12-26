/* GT PSP EBOOT 0x0033ad84 - leaf helper */
#include "p2r4_b12_00.h"
s32 gen_p2r4_b12_00_0033ad84(s32 *object, u32 *object2)
{
  s32 state;
  s32 offset;
  s32 *aux_ptr;
  s32 delta;
  s32 distance;
  if (((*object2) != 0) && ((*object2) < 0x4fd))
  {
    distance = 0;
    state = *object;
    aux_ptr = object;
    while (1)
    {
      delta = distance << 3;
      aux_ptr = (s32 *) (((u8 *) aux_ptr) + 24);
      offset = distance << 5;
      if (state == 0)
        break;
      distance = distance + 1;
      if (distance == 0x20)
      {
        delta = 0x100;
        offset = 0x400;
        goto label_1;
      }
      state = *aux_ptr;
    }

    if (distance != 0x1f)
    {
      label_1:
      FUN_0033a744(((u8 *) object) + (offset - delta), object2);

      return distance;
    }
  }
  return -1;
}
