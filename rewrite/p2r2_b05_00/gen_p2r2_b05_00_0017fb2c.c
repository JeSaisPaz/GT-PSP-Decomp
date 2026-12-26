/* GT PSP EBOOT 0x0017fb2c - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017fb2c(Arg0Object_c2df25 *value, Arg1Object_b076cc *value2, s32 value3)
{
  Frame_0017fb2c frame;
  u32 word;
  u32 data_word;
  float value_f;
  float scale_f;
  u8 result;
  u32 field_value;
  u32 raw_word;
  float ratio_f;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  FUN_0024957c(value2, GT_LOAD_P(s8, value->ptr_30));
  ratio_f = value->f32_c0;
  value2->f32_20 = value->f32_bc;
  value2->f32_24 = ratio_f;
  value2->f32_5c = value->f32_48;
  call_result = FUN_776f_00160254(1.0f, ((void *) value) + 0x50);
  value2->u32_40 = call_result;
  value2->f32_60 = value->f32_70;
  out_value = FUN_776f_00160254(1.0f, ((void *) value) + 0x80);
  value2->u32_44 = out_value;
  field_value = value2->u32_58;
  value2->f32_68 = value->f32_a0;
  value2->f32_64 = value->f32_a4;
  raw_word = (value->u8_34 & 1) << 10;
  value2->u32_58 = (field_value & 0xfffffbff) | raw_word;
  word = (value->u8_35 & 1) << 0xb;
  value2->u32_58 = ((field_value & 0xfffff3ff) | raw_word) | word;
  data_word = (value->u8_39 & 1) << 0xe;
  value2->u32_58 = (((field_value & 0xffffb3ff) | raw_word) | word) | data_word;
  value2->u32_58 = ((((field_value & 0xffffb1ff) | raw_word) | word) | data_word) | ((value->u8_36 & 1) << 9);
  status_value = FUN_776f_00160254(1.0f, ((void *) value) + 0x10);
  value2->u32_3c = status_value;
  value2->u32_58 = (value2->u32_58 & 0xffffefff) | ((value->u8_a8 & 1) << 0xc);
  scale_f = gen_data_004da764;
  value_f = gen_data_004da760;
  if (value3 == 0)
  {
    value2->f32_48 = GenBitsF32((u32) 0);
    value2->f32_4c = GenBitsF32((u32) 0);
    value2->f32_50 = GenAddF(scale_f, 0.0f);
    value2->f32_54 = GenAddF(value_f, 0.0f);
  }
  else
  {
    FUN_257a_00165b98(value3, &frame.slot_20, &frame.slot_1c, &frame.slot_18, &frame.slot_14);
    value2->f32_48 = frame.slot_20;
    value2->f32_4c = frame.slot_1c;
    value2->f32_50 = GenAddF(frame.slot_20, frame.slot_18);
    value2->f32_54 = GenAddF(frame.slot_1c, frame.slot_14);
  }
  if (value->u8_38 == '\0')
  {
    FUN_00249738(0.0f, 0, value2);
    raw_word = value2->u32_58;
  }
  else
  {
    result = FUN_00248ce8(value2, value->u32_3c);
    value2->u8_58 = result;
    raw_word = value2->u32_58 | 0x100;
    value2->u32_58 = raw_word;
  }
  value2->u32_58 = (raw_word & 0xfffeffff) | ((value->u8_a9 & 1) << 0x10);
  return;
}
