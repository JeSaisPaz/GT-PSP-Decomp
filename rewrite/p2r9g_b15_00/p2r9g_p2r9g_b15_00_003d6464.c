/* GT PSP EBOOT 0x003d6464 - leaf helper */
#include "p2r9g_b15_00.h"
u32 *p2r9g_p2r9g_b15_00_003d6464(u32 *object, s32 value2, Arg2Object_9eba0d *object3)
{
  s32 state;
  s32 offset;
  s32 delta;
  s32 distance;
  void *aux_ptr;
  distance = (value2 - ((s32) ((__INTPTR_TYPE__) object))) >> 3;
  if (0 < distance)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
    delta = (value2 - ((s32) ((__INTPTR_TYPE__) object))) >> 4;
    do
    {
      state = FUN_00331fd8(object[delta * 2], aux_ptr);
      offset = distance - delta;
      distance = delta;
      if (state < 0)
      {
        object = (u32 *) ((((u8 *) object) + ((delta * 2) * 4)) + 8);
        distance = offset + (-1);
      }
      delta = distance >> 1;
    }
    while (0 < distance);
  }
  return object;
}
