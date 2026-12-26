/* GT PSP EBOOT 0x00205824 - leaf helper */
#include "p2r4_b08_00.h"
void gen_p2r4_b08_00_00205824(float fvalue, Arg1Object_c3d786 *value2)
{
  Frame_00205824 frame;
  s32 offset;
  s32 delta;
  LocalView_p2r4_b08_00_00205824_ptr *object_ptr;
  s32 distance;
  s32 stride;
  s32 state;
  s32 amount;
  s32 adjustment;
  s32 status;
  float value_f;
  float scale_f;
  object_ptr = (void *) (&value2->s32_e8);
  delta = (value2->s32_ec - value2->s32_e8) >> 2;
  status = ((value2->s32_f8 - value2->s32_f4) >> 2) + 1;
  state = delta + 1;
  frame.slot_50 = fvalue;
  if (fvalue < 0.0f)
  {
    frame.slot_50 = 0.0f;
  }
  if (1.0f < frame.slot_50)
  {
    frame.slot_50 = 1.0f;
  }
  adjustment = 0;
  value_f = 0.0f;
  if (delta < 1)
  {
    label_1:
    if (delta != adjustment)
    {
      delta = object_ptr->s32_0;
      goto label_2;
    }

  }
  else
  {
    scale_f = 0.0f;
    do
    {
      value_f = *((float *) (((u8 *) GT_LOAD_P(void, value2->voidptr_e8)) + (adjustment * 4)));
      if ((scale_f <= frame.slot_50) && (frame.slot_50 <= value_f))
      {
        FUN_0040f9e8(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (adjustment * 4)), &frame.slot_50);
        value_f = scale_f;
        goto label_1;
      }
      adjustment = adjustment + 1;
      scale_f = value_f;
    }
    while (delta != adjustment);
  }
  if (value_f <= frame.slot_50)
  {
    if (frame.slot_50 <= 1.0f)
    {
      FUN_0040f9e8(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (delta * 4)), &frame.slot_50);
      delta = object_ptr->s32_0;
    }
    else
    {
      delta = object_ptr->s32_0;
    }
  }
  else
  {
    delta = object_ptr->s32_0;
  }
  label_2:
  frame.slot_4c = ((value2->s32_ec - delta) >> 2) + 1;

  delta = status * frame.slot_4c;
  frame.slot_6c = 0;
  amount = 0;
  distance = delta * 0x10;
  frame.slot_68 = 0;
  frame.slot_64 = 0;
  offset = fn_str_pdi_ablock_2dd3_00331840(0x10, distance);
  frame.slot_64 = offset + distance;
  frame.slot_6c = offset;
  frame.slot_68 = offset;
  FUN_001f609c(frame.slot_60);
  FUN_0040e51c(offset, delta, frame.slot_60, frame.slot_6f);
  FUN_001f5b74(frame.slot_60);
  frame.slot_68 = distance + frame.slot_6c;
  if (0 < status)
  {
    do
    {
      if (0 < state)
      {
        stride = 0;
        offset = 0;
        delta = amount * frame.slot_4c;
        distance = (amount * state) * 0x10;
        do
        {
          FUN_fb5b_001f7570(frame.slot_6c + ((stride + delta) * 0x10), value2->s32_100 + distance);
          if (offset == adjustment)
          {
            stride = stride + 1;
            FUN_fb5b_001f7570(frame.slot_6c + ((stride + delta) * 0x10), value2->s32_100 + distance);
          }
          offset = offset + 1;
          stride = stride + 1;
          distance = distance + 0x10;
        }
        while (state != offset);
      }
      amount = amount + 1;
    }
    while (status != amount);
  }
  if ((&value2->s32_100) != (&frame.slot_6c))
  {
    FUN_0040ee58(&value2->s32_100, &frame.slot_6c);
  }
  FUN_0040e060(frame.slot_6c, frame.slot_68, &frame.slot_70);
  if (frame.slot_6c != 0)
  {
    FUN_00331254(frame.slot_6c);
  }
  return;
}
