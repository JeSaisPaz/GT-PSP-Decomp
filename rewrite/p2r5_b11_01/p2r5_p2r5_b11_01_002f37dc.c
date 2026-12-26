/* GT PSP EBOOT 0x002f37dc - leaf helper */
#include "p2r5_b11_01.h"
void p2r5_p2r5_b11_01_002f37dc(float fvalue, Arg1Object_ab5f0f *value2)
{
  u8 word;
  s8 state;
  u16 offset;
  u32 delta;
  u32 value;
  u32 distance;
  s16 stride;
  void *cursor;
  float value_f;
  float scale_f;
  stride = value2->s16_14;
  if (0 < stride)
  {
    return;
  }
  scale_f = value2->f32_10;
  distance = (u32) value2->u16_c;
  cursor = GT_LOAD_P(void, value2->voidptr_8);
  fvalue = GenAddF(scale_f, fvalue);
  value2->f32_10 = fvalue;
  while (value_f = GenAbsF(*((float *) (((s32) (distance * 8)) + cursor))), value_f <= fvalue)
  {
    offset = value2->u16_e;
    distance = (u32) offset;
    state = ((u8) value2->s8_1);
    value2->f32_10 = GenSubF(fvalue, value_f);
    value2->u16_c = offset;
    if (state == '\x01')
    {
      if (distance == 0)
      {
        value2->u8_16 = 1;
      }
      else
        if (distance == (value2->u16_4 - 1))
      {
        value2->u8_16 = 0xff;
      }
      distance = (u32) value2->u16_c;
      value2->u16_e = value2->u16_c + ((s16) value2->s8_16);
    }
    else
      if (state == '\0')
    {
      if (distance == (value2->u16_4 - 1))
      {
        value2->u16_e = 0;
      }
      else
      {
        label_1:
        value2->u16_e = offset + 1;

      }
    }
    else
      if (state == '\x02')
    {
      word = distance != (value2->u16_4 - 1);
      distance = (u32) value2->u16_c;
      if (word)
        goto label_1;
      value2->f32_10 = GenBitsF32((u32) 0);
    }
    if ((*((float *) (((s32) (distance * 8)) + cursor))) < 0.0f)
    {
      stride = stride + 1;
      value2->s16_14 = stride;
    }
    fvalue = 0.0f;
    if (stride < 1)
    {
      fvalue = value2->f32_10;
    }
    else
    {
      value2->f32_10 = GenBitsF32((u32) 0);
    }
  }

  do
  {
    if (0.0f <= fvalue)
    {
      label_2:
      value2->u8_17 = 1;

      return;
    }
    if (((*((float *) (((distance & 0xffff) * 8) + cursor))) < 0.0f) && (0.0f <= scale_f))
    {
      value2->s16_14 = stride + 1;
      stride = stride + 1;
    }
    if (0 < stride)
    {
      value2->f32_10 = GenBitsF32((u32) 0);
      goto label_2;
    }
    state = ((u8) value2->s8_1);
    value2->s16_e = (s16) distance;
    if (state == '\x01')
    {
      if ((distance & 0xffff) == 0)
      {
        value2->u8_16 = 0xff;
      }
      else
        if ((distance & 0xffff) == (value2->u16_4 - 1))
      {
        value2->u8_16 = 1;
      }
      value = distance - ((s32) value2->s8_16);
      value2->s16_c = (s16) value;
      label_3:
      delta = value & 0xffff;

    }
    else
    {
      if (state == '\0')
      {
        value = (distance & 0xffff) - 1;
        if ((distance & 0xffff) == 0)
        {
          value = value2->u16_4 - 1;
          value2->s16_c = (s16) value;
        }
        else
        {
          value2->s16_c = (s16) value;
        }
        goto label_3;
      }
      delta = distance & 0xffff;
      value = distance;
      if (state == '\x02')
      {
        value = delta - 1;
        if (delta == 0)
        {
          fvalue = 0.0f;
          value2->u16_e = (value2->u16_4 < 2) ^ 1;
          value2->f32_10 = GenBitsF32((u32) 0);
          value = distance;
        }
        else
        {
          value2->s16_c = (s16) value;
        }
        goto label_3;
      }
    }
    scale_f = GenAddF(fvalue, GenAbsF(*((float *) ((delta * 8) + cursor))));
    value2->f32_10 = scale_f;
    distance = value;
    fvalue = scale_f;
  }
  while (1);
}
