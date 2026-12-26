/* GT PSP EBOOT 0x0031c68c - leaf helper */
#include "p2r9s_b12_00.h"
u8 p2r9s_p2r9s_b12_00_0031c68c(Arg0Object_f8942a *object, s32 value2)
{
  u32 state;
  u32 offset;
  u32 delta;
  u32 distance;
  u32 stride;
  distance = object->u32_4;
  stride = object->u32_8;
  if (distance == stride)
  {
    return 0;
  }
  offset = object->u32_0;
  delta = offset + value2;
  object->u32_0 = delta;
  if (((s8) object->u8_c) == '\0')
  {
    if (((s32) delta) < ((s32) distance))
    {
      object->u32_0 = distance;
      delta = distance;
    }
    if (((s32) delta) < ((s32) stride))
    {
      state = offset ^ delta;
      goto label_1;
    }
    delta = stride - 1;
    object->u32_0 = delta;
  }
  else
  {
    if ((((s32) delta) < ((s32) distance)) || (((s32) stride) <= ((s32) delta)))
    {
      object->u8_d = 1;
    }
    else
    {
      object->u8_d = 0;
    }
    if (((s32) delta) < ((s32) distance))
    {
      do
      {
        delta = delta + (stride - distance);
        object->u32_0 = delta;
      }
      while (((s32) delta) < ((s32) distance));
    }
    state = offset ^ delta;
    if (((s32) delta) < ((s32) stride))
      goto label_1;
    for (delta = delta - (stride - distance); ((s32) stride) <= ((s32) delta); delta = delta - (stride - distance))
    {
    }

    object->u32_0 = delta;
  }
  state = offset ^ delta;
  label_1:
  return state != 0;

}
