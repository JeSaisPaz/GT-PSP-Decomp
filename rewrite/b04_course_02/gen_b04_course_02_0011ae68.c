/* GT PSP EBOOT 0x0011ae68 - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_0011ae68(u32 value, Arg1Object_676e03 *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_0011ae68 frame;
  u32 result;
  s32 state;
  LocalView_b04_course_02_0011ae68_ptr *object_ptr;
  float value_f;
  float scale_f;
  state = value2->s32_21c;
  if (state == 1)
  {
    if (value2->s32_220 == 0)
    {
      value2->u8_c0 = 1;
      value2->u32_220 = 1;
      value_f = value2->f32_218;
    }
    else
    {
      value_f = value2->f32_218;
    }
    value2->u32_224 = 1;
    scale_f = GenDivF(GenSubF(value_f, 180.0f), 120.0f);
    if (300.0f <= value_f)
    {
      value2->u32_21c = 2;
      value2->u32_220 = 0;
    }
  }
  else
    if (state == 2)
  {
    if (value2->s32_220 == 0)
    {
      value2->u32_220 = 1;
      value2->u8_c0 = 1;
      value_f = value2->f32_218;
    }
    else
    {
      value_f = value2->f32_218;
    }
    value2->u32_224 = 2;
    scale_f = GenDivF(GenSubF(value_f, 300.0f), 180.0f);
    if (480.0f <= value_f)
    {
      FUN_caf3_001241e4(value2->u32_1e0, 3);
      value2->u32_220 = 0;
      value2->s32_21c = value2->s32_21c + 1;
    }
  }
  else
  {
    scale_f = 0.0f;
    if (state == 0)
    {
      value_f = value2->f32_218;
      scale_f = GenDivF(value_f, 180.0f);
      if (value2->s32_224 < 0)
      {
        value2->u32_224 = 0;
        result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
        value_f = (float) FUN_5f0c_0031aff8(result);
        value2->f32_228 = GenBitsF32((u32) gt_fpu_trunc_w(GenAddF(value_f, value_f)));
        if (value3 == '\0')
        {
          value_f = value2->f32_218;
        }
        else
        {
          value_f = value2->f32_218;
          value2->f32_228 = GenBitsF32((u32) 1);
        }
      }
      value2->u32_224 = 0;
      if (180.0f <= value_f)
      {
        value2->u32_220 = 0;
        value2->s32_21c = value2->s32_21c + 1;
      }
    }
  }
  if (1.0f < scale_f)
  {
    scale_f = 1.0f;
  }
  if (gt_fpu_bits(value2->f32_228) == 1)
  {
    object_ptr = (LocalView_b04_course_02_0011ae68_ptr *) (((u8 *) gen_arru32_004ee2a4) + (value2->s32_224 * 0x48));
  }
  else
  {
    object_ptr = (LocalView_b04_course_02_0011ae68_ptr *) (((u8 *) gen_arru32_004ee37c) + (value2->s32_224 * 0x48));
  }
  frame.slot_80 = object_ptr->u32_0;
  frame.slot_68 = object_ptr->u32_18;
  frame.slot_7c = object_ptr->u32_4;
  frame.slot_64 = object_ptr->u32_1c;
  frame.slot_40 = object_ptr->u32_40;
  frame.slot_78 = object_ptr->u32_8;
  frame.slot_74 = object_ptr->u32_c;
  frame.slot_70 = object_ptr->u32_10;
  frame.slot_6c = object_ptr->u32_14;
  frame.slot_60 = object_ptr->u32_20;
  frame.slot_44 = object_ptr->u32_3c;
  frame.slot_48 = object_ptr->u32_38;
  frame.slot_5c = object_ptr->u32_24;
  frame.slot_58 = object_ptr->u32_28;
  frame.slot_54 = object_ptr->u32_2c;
  frame.slot_50 = object_ptr->u32_30;
  frame.slot_4c = object_ptr->u32_34;
  frame.slot_3c = object_ptr->u32_44;
  FUN_0011a2a8(scale_f, value, value2, &frame.slot_80);
  return value;
}
