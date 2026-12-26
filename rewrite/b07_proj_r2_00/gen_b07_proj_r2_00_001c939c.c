/* GT PSP EBOOT 0x001c939c - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c939c(Arg1Object_065e08 *value, Arg1Object_065e08 *value2)
{
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  u32 payload;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  FUN_00191138(value, value2);
  if (value2 == 0)
  {
    return;
  }
  payload = value2->u32_130;
  scale_f = value2->f32_134;
  value_f = value2->f32_138;
  factor_f = value2->f32_13c;
  ratio_f = value2->f32_140;
  delta_f = value2->f32_144;
  weight_f = value2->f32_148;
  value->u32_12c = value2->u32_12c;
  value->u32_130 = payload;
  value->f32_134 = scale_f;
  value->f32_138 = value_f;
  value->f32_13c = factor_f;
  value->f32_140 = ratio_f;
  value->f32_144 = delta_f;
  value->f32_148 = weight_f;
  token = value->u32_14c;
  word = value2->u32_14c & 1;
  value->u32_14c = (token & 0xfffffffe) | word;
  data_word = value2->u32_14c & 2;
  value->u32_14c = ((token & 0xfffffffc) | word) | data_word;
  field_value = value2->u32_14c & 4;
  value->u32_14c = (((token & 0xfffffff8) | word) | data_word) | field_value;
  raw_word = value2->u32_14c & 8;
  value->u32_14c = ((((token & 0xfffffff0) | word) | data_word) | field_value) | raw_word;
  bits = value2->u32_14c & 0x10;
  value->u32_14c = (((((token & 0xffffffe0) | word) | data_word) | field_value) | raw_word) | bits;
  code_word = value2->u32_14c & 0x20;
  value->u32_14c = ((((((token & 0xffffffc0) | word) | data_word) | field_value) | raw_word) | bits) | code_word;
  value->u32_14c = (((((((token & 0xffffff80) | word) | data_word) | field_value) | raw_word) | bits) | code_word) | (value2->u32_14c & 0x40);
  FUN_6c6e_003815e0(((void *) value) + 0x150, ((void *) value2) + 0x150);
  return;
}
