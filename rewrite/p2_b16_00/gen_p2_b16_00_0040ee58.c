/* GT PSP EBOOT 0x0040ee58 - leaf helper */
#include "p2_b16_00.h"
Arg0Object_20387f *gen_p2_b16_00_0040ee58(Arg0Object_20387f *object, Arg1Object_31e67e *object2)
{
  Frame_0040ee58 frame;
  u32 offset;
  s32 delta;
  s32 distance;
  s32 stride;
  s32 amount;
  u32 adjustment;
  u32 state;
  if (((void *) object2) != object)
  {
    amount = object2->s32_4;
    stride = object2->s32_0;
    delta = object->s32_0;
    state = (amount - stride) >> 4;
    if (((u32) ((object->s32_8 - delta) >> 4)) < state)
    {
      distance = state * 0x10;
      delta = fn_str_pdi_ablock_2dd3_00331840(0x10, distance);
      FUN_0040e1c8(stride, amount, delta, &frame.slot_30);
      FUN_0040e060(object->s32_0, object->s32_4, frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_5ca4_00331254(object->s32_0);
      }
      object->s32_8 = delta + distance;
      object->s32_0 = delta;
    }
    else
    {
      distance = object->s32_4;
      offset = (distance - delta) >> 4;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          adjustment = 0;
          do
          {
            adjustment = adjustment + 1;
            FUN_fb5b_001f7570(delta, stride);
            stride = stride + 0x10;
            delta = delta + 0x10;
          }
          while (offset != adjustment);
          stride = object2->s32_0;
          amount = object2->s32_4;
          delta = object->s32_0;
          distance = object->s32_4;
        }
        FUN_0040e1c8(stride + ((distance - delta) & 0xfffffff0U), amount, distance, &frame.slot_2f);
        distance = state << 4;
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            offset = offset + 1;
            FUN_fb5b_001f7570(delta, stride);
            stride = stride + 0x10;
            delta = delta + 0x10;
          }
          while (state != offset);
          distance = object->s32_4;
        }
        FUN_0040e284(delta, distance, &frame.slot_2e);
        distance = state << 4;
      }
    }
    object->s32_4 = object->s32_0 + distance;
  }
  return object;
}
