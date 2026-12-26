/* GT PSP EBOOT 0x00101300 - leaf helper */
#include "p2r9g_b04_00.h"
Arg1Object_66c18b *p2r9g_p2r9g_b04_00_00101300(float fvalue, Arg1Object_66c18b *object2, Arg2Object_9f4dd6 *value3, s32 value4)
{
  Frame_00101300 frame;
  u32 *aux_ptr;
  float *temp_ptr;
  u32 *call_ptr;
  s32 offset;
  s32 delta;
  u32 state;
  u32 distance;
  s32 stride;
  u32 amount;
  if ((fvalue <= 0.0f) || (value3->f32_14 < fvalue))
  {
    frame.slot_3c = 0xffffffff;
    offset = 0;
    frame.slot_40 = 0;
    do
    {
      aux_ptr = (u32 *) ((__INTPTR_TYPE__) (offset + value4));
      call_ptr = (u32 *) (((u8 *) frame.slot_7c) + offset);
      offset = offset + 4;
      *call_ptr = *aux_ptr;
    }
    while (offset != 0xc);
    frame.slot_7c[1] = GenAddF(frame.slot_7c[1], 0.5f);
    FUN_00100a04(value3, frame.slot_70, frame.slot_7c);
    frame.slot_8c = frame.slot_40;
    frame.slot_88 = frame.slot_3c;
    frame.slot_84 = (float) FUN_00100e08(value3, frame.slot_7c, &frame.slot_8c);
    if (frame.slot_84 < 0.0f)
    {
      object2->f32_0 = 0.0f;
      object2->f32_4 = -1.0f;
      return object2;
    }
    frame.slot_90 = 0.0f;
    temp_ptr = &frame.slot_84;
    if (frame.slot_84 <= 0.0f)
    {
      temp_ptr = &frame.slot_90;
    }
    fvalue = *temp_ptr;
  }
  offset = FUN_000ff45c(fvalue, value3);
  distance = (u32) value3->u16_3c;
  if (distance != 0)
  {
    amount = 0;
    stride = offset;
    do
    {
      delta = stride - amount;
      stride = offset;
      if ((amount & 1) == 0)
      {
        stride = delta;
      }
      offset = stride + distance;
      if ((-1) < stride)
      {
        offset = stride;
      }
      amount = amount + 1;
      delta = 0;
      state = GenSrem(offset, (s32) distance) + 1;
      if (distance != state)
      {
        delta = state * 0x28;
      }
      FUN_00101000(&frame.slot_84, value3, value4, (void *) (((u8 *) GT_LOAD_P(void, value3->voidptr_60)) + (GenSrem(offset, (s32) distance) * 0x28)), (void *) (((u8 *) GT_LOAD_P(void, value3->voidptr_60)) + delta));
      if (0.0f <= frame.slot_80)
      {
        object2->f32_4 = frame.slot_80;
        object2->f32_0 = frame.slot_84;
        return object2;
      }
      distance = (u32) value3->u16_3c;
      offset = stride + amount;
    }
    while (((s32) amount) < ((s32) distance));
  }
  object2->f32_4 = -1.0f;
  object2->f32_0 = 0.0f;
  return object2;
}
