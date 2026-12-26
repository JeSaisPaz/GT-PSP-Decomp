/* GT PSP EBOOT 0x0013d9d8 - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_0013d9d8(float value, Arg1Object_fdba2c *value2, Arg2Object_3a4989 *value3, u32 value4_word, s32 value5, u32 value6)
{
  u8 value4 = (u8) value4_word;
  Frame_0013d9d8 frame;
  u8 result;
  s16 word;
  u8 data_word;
  float value_f;
  float scale_f;
  scale_f = GenMulF((float) value4, 0.01f);
  if ((value5 == 1) || (value5 == 3))
  {
    if (value3->s16_12 < 1)
    {
      word = value3->s16_10;
      goto label_1;
    }
    FUN_0015add8(value, scale_f, GenDivF(gt_fpu_cvt_s_w((s32) value3->s16_12), 100.0f), frame.slot_48, &frame.slot_44);
    value2->f32_14 = GenBitsF32((u32) frame.slot_44);
  }
  else
  {
    word = value3->s16_10;
    label_1:
    value2->f32_14 = GenMulF(scale_f, GenMulF(scale_f, GenMulF(gt_fpu_cvt_s_w((s32) word), 980.0f)));

  }
  value_f = FUN_0013d6b8(value4);
  if ((value5 - 1U) < 2)
  {
    if (0 < value3->s16_14)
    {
      if (0 < value3->s16_16)
      {
        data_word = 1;
        FUN_0015ae04(value, value2->f32_14, scale_f, GenDivF(gt_fpu_cvt_s_w((s32) value3->s16_14), 100.0f), GenDivF(gt_fpu_cvt_s_w((s32) value3->s16_16), 100.0f), &frame.slot_60, &frame.slot_5c, &frame.slot_58, &frame.slot_54, &frame.slot_50, &frame.slot_4c);
        frame.slot_70 = frame.slot_50;
        frame.slot_6c = frame.slot_4c;
        frame.slot_68 = frame.slot_60;
        frame.slot_64 = frame.slot_58;
        goto label_2;
      }
      goto label_3;
    }
    result = value3->u8_4;
  }
  else
  {
    label_3:
    result = value3->u8_4;

  }
  FUN_0013d6d4(&frame.slot_70, &frame.slot_68, &frame.slot_6c, &frame.slot_64, result, value3->u8_5, value3->u8_6, value3->u8_7);
  data_word = 0;
  label_2:
  FUN_0013d750(scale_f, value_f, &frame.slot_70, &frame.slot_68, &frame.slot_6c, &frame.slot_64);

  if (gen_u8_004da655 == '\0')
  {
    FUN_0013d784(gt_fpu_from_bits(frame.slot_70), gt_fpu_from_bits(frame.slot_68), gt_fpu_from_bits(frame.slot_6c), gt_fpu_from_bits(frame.slot_64), &value2->u32_18, &value2->u32_1c, &value2->u32_20, value6, gen_str_0049e288);
  }
  else
  {
    value2->u32_1c = frame.slot_68;
    value2->u32_18 = frame.slot_70;
    value2->u32_20 = frame.slot_6c;
    value2->u32_24 = frame.slot_64;
  }
  if (data_word)
  {
    frame.slot_70 = frame.slot_50;
    frame.slot_6c = frame.slot_4c;
    frame.slot_68 = frame.slot_5c;
    frame.slot_64 = frame.slot_54;
  }
  else
  {
    FUN_b5f5_0013d6d4(&frame.slot_70, &frame.slot_68, &frame.slot_6c, &frame.slot_64, value3->u8_8, value3->u8_9, value3->u8_a, value3->u8_b);
  }
  FUN_292e_0013d750(scale_f, value_f, &frame.slot_70, &frame.slot_68, &frame.slot_6c, &frame.slot_64);
  if (gen_u8_004da655 == '\0')
  {
    FUN_0013d784(gt_fpu_from_bits(frame.slot_70), gt_fpu_from_bits(frame.slot_68), gt_fpu_from_bits(frame.slot_6c), gt_fpu_from_bits(frame.slot_64), &value2->u32_28, &value2->u32_2c, &value2->u32_30, value6, gen_str_0049e290);
  }
  else
  {
    value2->u32_2c = frame.slot_68;
    value2->u32_28 = frame.slot_70;
    value2->u32_30 = frame.slot_6c;
    value2->u32_34 = frame.slot_64;
  }
  value2->f32_38 = GenBitsF32((u32) 0);
  value2->u32_50 = 0;
  value2->u8_5c = 0;
  value2->f32_38 = GenMulF(GenMulF((float) (*(u8 *) (void *) (((u8 *) value3) + 0x1)), 10.0f), 9.8f);
  value2->f32_3c = GenMulF(GenMulF((float) (*(u8 *) (void *) (((u8 *) value3) + 0x2)), 10000.0f), 9.8f);
  value2->f32_48 = GenMulF(GenMulF((float) (*(u8 *) (void *) (((u8 *) value3) + 0xd)), 10.0f), 9.8f);
  return;
}
