/* GT PSP EBOOT 0x003add0c - leaf helper */
#include "p2r9g_b14_01.h"
u32 *p2r9g_p2r9g_b14_01_003add0c(u32 *object, s32 value2, u32 *object3, FnPtr_003add0c_object4 object4)
{
  s32 state;
  s32 offset;
  s32 index;
  s32 delta;
  delta = (value2 - ((s32) ((__INTPTR_TYPE__) object))) >> 2;
  while (0 < delta)
  {
    index = delta >> 1;
    state = (*object4)(object[index], *object3);
    offset = delta - index;
    delta = index;
    if (state != 0)
    {
      delta = offset + (-1);
      object = (u32 *) ((((u8 *) object) + (index * 4)) + 4);
    }
  }

  return object;
}
