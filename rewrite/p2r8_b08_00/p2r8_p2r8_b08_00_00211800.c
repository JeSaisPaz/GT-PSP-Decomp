/* GT PSP EBOOT 0x00211800 - leaf helper */
#include "p2r8_b08_00.h"
u32 p2r8_p2r8_b08_00_00211800(Arg0Object_7ca54e *value, Arg1Object_3f9fa3 *object2, Arg1Object_3f9fa3 *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  Frame_00211800 frame;
  u8 word;
  u8 data_word;
  s32 state;
  u32 status;
  float value_f;
  float scale_f;
  frame.slot_30 = 10000.0f;
  if (value4 == '\0')
  {
    frame.slot_30 = 0.0f;
  }
  frame.slot_60 = GenAddF(frame.slot_30, (float) object2->f32_8);
  frame.slot_28 = GenAddF(frame.slot_30, (float) object3->f32_20);
  frame.slot_24 = GenAddF((float) object3->f32_24, 0.0f);
  frame.slot_5c = GenAddF((float) object2->f32_c, 0.0f);
  frame.slot_58 = GenAddF(frame.slot_30, (float) object2->f32_10);
  frame.slot_54 = GenAddF((float) object2->f32_14, 0.0f);
  frame.slot_50 = GenAddF(frame.slot_30, (float) object2->f32_18);
  frame.slot_4c = GenAddF((float) object2->f32_1c, 0.0f);
  frame.slot_48 = GenAddF(frame.slot_30, (float) object2->f32_20);
  frame.slot_44 = GenAddF((float) object2->f32_24, 0.0f);
  frame.slot_40 = GenAddF(frame.slot_30, (float) object3->f32_8);
  frame.slot_3c = GenAddF((float) object3->f32_c, 0.0f);
  frame.slot_38 = GenAddF(frame.slot_30, (float) object3->f32_10);
  frame.slot_34 = GenAddF((float) object3->f32_14, 0.0f);
  frame.slot_30 = GenAddF(frame.slot_30, (float) object3->f32_18);
  frame.slot_2c = GenAddF((float) object3->f32_1c, 0.0f);
  status = value->u32_34;
  if (object2->u32_0 == status)
  {
    label_1:
    word = 0;

  }
  else
  {
    state = FUN_002115b8(value, &frame.slot_60, &frame.slot_50, &frame.slot_70, &frame.slot_6c);
    status = value->u32_34;
    if (state == 0)
      goto label_1;
    word = 1;
  }
  if (object3->u32_0 != status)
  {
    state = FUN_002115b8(value, &frame.slot_40, &frame.slot_30, &frame.slot_68, &frame.slot_64);
    data_word = 1;
    if (state != 0)
      goto label_2;
  }
  data_word = 0;
  label_2:
  if (!word)
  {
    if (data_word)
    {
      return 0;
    }
    if (value->u8_11 == '\0')
    {
      status = object2->u32_0;
    }
    else
    {
      if (value4 == '\0')
      {
        status = p2r8_p2r8_b08_00_00211800(value, object2, object3, 1);
        return status;
      }
      status = object2->u32_0;
    }
    if (status == value->u32_34)
    {
      return 1;
    }
    if (value->u32_34 == object3->u32_0)
    {
      return 0;
    }
    return (u32) (status < object3->u32_0);
  }

  if (!data_word)
  {
    return 1;
  }
  status = object2->u32_4;
  if (value4 == '\0')
  {
    if (((s32) object3->u32_4) < ((s32) status))
    {
      return 1;
    }
    if (((s32) status) < ((s32) object3->u32_4))
    {
      return 0;
    }
  }
  else
  {
    if (((s32) status) < ((s32) object3->u32_4))
    {
      return 1;
    }
    if (((s32) object3->u32_4) < ((s32) status))
    {
      return 0;
    }
  }
  if (frame.slot_6c < frame.slot_64)
  {
    return 1;
  }
  if (frame.slot_6c <= frame.slot_64)
  {
    if (frame.slot_70 < frame.slot_68)
    {
      return 1;
    }
    if (frame.slot_70 <= frame.slot_68)
    {
      scale_f = GenMulF(GenAddF(value->f32_18, value->f32_20), 0.5f);
      value_f = GenSubF(GenMulF(GenAddF(frame.slot_5c, frame.slot_54), 0.5f), scale_f);
      if (value_f < 0.0f)
      {
        value_f = GenNegF(value_f);
      }
      scale_f = GenSubF(GenMulF(GenAddF(frame.slot_3c, frame.slot_34), 0.5f), scale_f);
      if (scale_f < 0.0f)
      {
        scale_f = GenNegF(scale_f);
      }
      if (scale_f <= value_f)
      {
        if (value_f <= scale_f)
        {
          return (u32) (object2->u32_0 < object3->u32_0);
        }
        return 0;
      }
      return 1;
    }
  }
  return 0;
}
