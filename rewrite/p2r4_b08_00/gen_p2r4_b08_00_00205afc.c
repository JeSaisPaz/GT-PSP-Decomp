/* GT PSP EBOOT 0x00205afc - leaf helper */
#include "p2r4_b08_00.h"
void gen_p2r4_b08_00_00205afc(float fvalue, Arg1Object_6eb376 *value2)
{
  Frame_00205afc frame;
  s32 offset;
  s32 delta;
  s32 distance;
  LocalView_p2r4_b08_00_00205afc_ptr *object_ptr;
  s32 stride;
  s32 amount;
  s32 adjustment;
  s32 increment;
  s32 shift;
  float value_f;
  float scale_f;
  object_ptr = (void *) (&value2->s32_f4);
  distance = (value2->s32_f8 - value2->s32_f4) >> 2;
  frame.slot_4c = ((value2->s32_ec - value2->s32_e8) >> 2) + 1;
  frame.slot_50 = fvalue;
  if (fvalue < 0.0f)
  {
    frame.slot_50 = 0.0f;
  }
  if (1.0f < frame.slot_50)
  {
    frame.slot_50 = 1.0f;
  }
  shift = 0;
  value_f = 0.0f;
  if (distance < 1)
  {
    label_1:
    if (distance != shift)
    {
      offset = object_ptr->s32_0;
      goto label_2;
    }

  }
  else
  {
    scale_f = 0.0f;
    do
    {
      value_f = *((float *) (((u8 *) GT_LOAD_P(void, value2->voidptr_f4)) + (shift * 4)));
      if ((scale_f <= frame.slot_50) && (frame.slot_50 <= value_f))
      {
        FUN_0040f9e8(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (shift * 4)), &frame.slot_50);
        value_f = scale_f;
        goto label_1;
      }
      shift = shift + 1;
      scale_f = value_f;
    }
    while (distance != shift);
  }
  offset = object_ptr->s32_0;
  if ((value_f <= frame.slot_50) && (frame.slot_50 <= 1.0f))
  {
    FUN_011a_0040f9e8(object_ptr, offset + (distance * 4), &frame.slot_50);
    offset = object_ptr->s32_0;
  }
  label_2:
  frame.slot_6c = 0;

  frame.slot_68 = 0;
  offset = frame.slot_4c * (((value2->s32_f8 - offset) >> 2) + 1);
  frame.slot_64 = 0;
  increment = 0;
  stride = offset * 0x10;
  delta = fn_str_pdi_ablock_2dd3_00331840(0x10, stride);
  frame.slot_64 = delta + stride;
  adjustment = frame.slot_4c * 0x10;
  frame.slot_6c = delta;
  frame.slot_68 = delta;
  FUN_001f609c(frame.slot_60);
  FUN_0040e51c(delta, offset, frame.slot_60, frame.slot_6f);
  FUN_001f5b74(frame.slot_60);
  frame.slot_68 = stride + frame.slot_6c;
  if (0 < frame.slot_4c)
  {
    do
    {
      if (0 < (distance + 1))
      {
        stride = increment << 4;
        amount = 0;
        offset = stride;
        delta = stride;
        do
        {
          FUN_fb5b_001f7570(frame.slot_6c + stride, value2->s32_100 + offset);
          if (amount == shift)
          {
            delta = delta + adjustment;
            stride = stride + adjustment;
            FUN_fb5b_001f7570(frame.slot_6c + delta, offset + value2->s32_100);
          }
          amount = amount + 1;
          offset = offset + adjustment;
          stride = stride + adjustment;
          delta = delta + adjustment;
        }
        while ((distance + 1) != amount);
      }
      increment = increment + 1;
    }
    while (frame.slot_4c != increment);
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
