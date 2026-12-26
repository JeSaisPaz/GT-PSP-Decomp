/* GT PSP EBOOT 0x0011ab20 - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_0011ab20(u32 value, Arg1Object_676e03 *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_0011ab20 frame;
  u32 result;
  s32 kind;
  s32 state;
  LocalView_b04_course_02_0011ab20_ptr *object_ptr;
  float scale_f;
  float ratio_f;
  state = value2->s32_21c;
  if (state == 1)
  {
    if (value2->s32_220 == 0)
    {
      value2->u32_220 = 1;
      value2->u8_c0 = 1;
      scale_f = value2->f32_218;
    }
    else
    {
      scale_f = value2->f32_218;
    }
    state = 1;
    value2->u32_224 = 1;
    ratio_f = GenDivF(GenSubF(scale_f, 180.0f), 60.0f);
    if (240.0f <= scale_f)
    {
      value2->u32_21c = 2;
      value2->u32_220 = 0;
    }
  }
  else
    if (state < 2)
  {
    if (state != 0)
      goto label_1;
    scale_f = value2->f32_218;
    state = value2->s32_224;
    ratio_f = GenDivF(scale_f, 180.0f);
    if (state < 0)
    {
      value2->u32_224 = 0;
      result = FUN_4218_0031ad60(gen_arrs32_004ee8a8);
      scale_f = (float) FUN_5f0c_0031aff8(result);
      value2->f32_228 = GenBitsF32((u32) gt_fpu_trunc_w(GenMulF(scale_f, 4.0f)));
      if (value3 == '\0')
      {
        scale_f = value2->f32_218;
        state = value2->s32_224;
      }
      else
      {
        scale_f = value2->f32_218;
        state = value2->s32_224;
        value2->f32_228 = GenBitsF32((u32) 3);
      }
    }
    if (180.0f <= scale_f)
    {
      value2->u32_220 = 0;
      value2->s32_21c = value2->s32_21c + 1;
    }
  }
  else
    if (state == 2)
  {
    if (value2->s32_220 == 0)
    {
      value2->u32_220 = 1;
      value2->u8_c0 = 1;
      scale_f = value2->f32_218;
    }
    else
    {
      scale_f = value2->f32_218;
    }
    state = 2;
    value2->u32_224 = 2;
    ratio_f = GenDivF(GenSubF(scale_f, 240.0f), 60.0f);
    if (300.0f <= scale_f)
    {
      value2->u32_21c = 3;
      value2->u32_220 = 0;
    }
  }
  else
  {
    if (state == 3)
    {
      if (value2->s32_220 == 0)
      {
        value2->u32_220 = 1;
        value2->u8_c0 = 1;
        result = value2->u32_1e0;
      }
      else
      {
        result = value2->u32_1e0;
      }
      ratio_f = 0.0f;
      FUN_de2c_001241e4(result, 0);
      state = value2->s32_224;
      value2->u32_220 = 0;
      value2->s32_21c = value2->s32_21c + 1;
      goto label_2;
    }
    label_1:
    ratio_f = 0.0f;

    state = value2->s32_224;
  }
  if (1.0f < ratio_f)
  {
    ratio_f = 1.0f;
  }
  label_2:
  kind = (s32) gt_fpu_bits(value2->f32_228);

  if (kind == 2)
  {
    object_ptr = (LocalView_b04_course_02_0011ab20_ptr *) (((u8 *) gen_arru32_004ee52c) + (state * 0x48));
  }
  else
    if (kind == 3)
  {
    object_ptr = (LocalView_b04_course_02_0011ab20_ptr *) (((u8 *) gen_arru32_004ee454) + (state * 0x48));
  }
  else
    if (kind == 1)
  {
    object_ptr = (LocalView_b04_course_02_0011ab20_ptr *) (((u8 *) gen_arru32_004ee604) + (state * 0x48));
  }
  else
  {
    object_ptr = (LocalView_b04_course_02_0011ab20_ptr *) (((u8 *) gen_arru32_004ee6dc) + (state * 0x48));
  }
  frame.slot_70 = object_ptr->u32_0;
  frame.slot_58 = object_ptr->u32_18;
  frame.slot_6c = object_ptr->u32_4;
  frame.slot_54 = object_ptr->u32_1c;
  frame.slot_30 = object_ptr->u32_40;
  frame.slot_68 = object_ptr->u32_8;
  frame.slot_64 = object_ptr->u32_c;
  frame.slot_60 = object_ptr->u32_10;
  frame.slot_5c = object_ptr->u32_14;
  frame.slot_50 = object_ptr->u32_20;
  frame.slot_34 = object_ptr->u32_3c;
  frame.slot_38 = object_ptr->u32_38;
  frame.slot_4c = object_ptr->u32_24;
  frame.slot_48 = object_ptr->u32_28;
  frame.slot_44 = object_ptr->u32_2c;
  frame.slot_40 = object_ptr->u32_30;
  frame.slot_3c = object_ptr->u32_34;
  frame.slot_2c = object_ptr->u32_44;
  FUN_0011a2a8(ratio_f, value, value2, &frame.slot_70);
  return value;
}
