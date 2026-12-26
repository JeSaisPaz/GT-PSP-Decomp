/* GT PSP EBOOT 0x00374850 - leaf helper */
#include "p2r5_b13_01.h"
u32 p2r5_p2r5_b13_01_00374850(void *value, u32 value2, u32 value3, Arg3Object_c58012 *object4)
{
  u32 offset;
  s32 state;
  u32 delta;
  u32 distance;
  void *aux_ptr;
  offset = value3 * value2;
  if (offset == 0)
  {
    return 0;
  }
  delta = object4->s32_4;
  if (((s32) delta) < 0)
  {
    delta = 0;
    object4->s32_4 = 0;
  }
  distance = offset;
  while (1)
  {
    if (distance <= delta)
    {
      FUN_8369_00375a88(value, GT_LOAD_P(void, object4->voidptr_0), distance);
      object4->s32_0 = object4->s32_0 + distance;
      object4->s32_4 = object4->s32_4 - distance;
      return value3;
    }
    distance = distance - delta;
    aux_ptr = ((u8 *) value) + (s32) delta;
    FUN_8369_00375a88(value, GT_LOAD_P(void, object4->voidptr_0), delta);
    object4->s32_0 = object4->s32_0 + delta;
    state = FUN_003770cc(object4);
    if (state != 0)
      break;
    delta = object4->s32_4;
    value = aux_ptr;
  }

  if (value2 == 0)
  {
    GenTrap();
  }
  return (offset - distance) / value2;
}
