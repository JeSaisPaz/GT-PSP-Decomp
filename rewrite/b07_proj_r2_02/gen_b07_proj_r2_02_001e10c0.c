/* GT PSP EBOOT 0x001e10c0 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e10c0(Arg1Object_addebc *value, Arg1Object_addebc *value2)
{
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  FUN_00196a68(value, value2);
  if (value2 != 0)
  {
    code_word = value2->u32_130;
    scale_f = value2->f32_134;
    value_f = value2->f32_138;
    factor_f = value2->f32_13c;
    ratio_f = value2->f32_140;
    delta_f = value2->f32_144;
    weight_f = value2->f32_148;
    time_f = value2->f32_14c;
    value->u32_12c = value2->u32_12c;
    value->u32_130 = code_word;
    value->f32_134 = scale_f;
    value->f32_138 = value_f;
    value->f32_13c = factor_f;
    value->f32_140 = ratio_f;
    value->f32_144 = delta_f;
    value->f32_148 = weight_f;
    value->f32_14c = time_f;
    bits = value->u32_150;
    word = value2->u32_150 & 1;
    value->u32_150 = (bits & 0xfffffffe) | word;
    data_word = value2->u32_150 & 2;
    value->u32_150 = ((bits & 0xfffffffc) | word) | data_word;
    field_value = value2->u32_150 & 4;
    value->u32_150 = (((bits & 0xfffffff8) | word) | data_word) | field_value;
    raw_word = value2->u32_150 & 8;
    value->u32_150 = ((((bits & 0xfffffff0) | word) | data_word) | field_value) | raw_word;
    value->u32_150 = (((((bits & 0xffffffe0) | word) | data_word) | field_value) | raw_word) | (value2->u32_150 & 0x10);
  }
  return;
}
