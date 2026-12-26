/* GT PSP EBOOT 0x0017ff74 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017ff74(Arg0Object_128f40 *value, Arg1Object_47d512 *object2)
{
  u32 word;
  u32 data_word;
  LocalView_p2r2_b05_00_0017ff74_tmp3 *object_ptr;
  u8 result;
  float value_f;
  u32 field_value;
  u32 raw_word;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  object_ptr = (LocalView_p2r2_b05_00_0017ff74_tmp3 *) GT_LOAD_P(void, gen_ptr_004f28e8);
  scale_f = FUN_001a4bf4(object2);
  FUN_0024957c(object_ptr, GT_LOAD_P(s8, value->ptr_30));
  ratio_f = value->f32_c0;
  object_ptr->f32_20 = value->f32_bc;
  object_ptr->f32_24 = ratio_f;
  object_ptr->f32_5c = value->f32_48;
  call_result = FUN_776f_00160254(scale_f, ((void *) value) + 0x50);
  object_ptr->u32_40 = call_result;
  object_ptr->f32_60 = value->f32_70;
  out_value = FUN_776f_00160254(scale_f, ((void *) value) + 0x80);
  object_ptr->u32_44 = out_value;
  field_value = object_ptr->u32_58;
  object_ptr->f32_68 = value->f32_a0;
  object_ptr->f32_64 = value->f32_a4;
  raw_word = (value->u8_34 & 1) << 10;
  object_ptr->u32_58 = (field_value & 0xfffffbff) | raw_word;
  word = (value->u8_35 & 1) << 0xb;
  object_ptr->u32_58 = ((field_value & 0xfffff3ff) | raw_word) | word;
  data_word = (value->u8_39 & 1) << 0xe;
  object_ptr->u32_58 = (((field_value & 0xffffb3ff) | raw_word) | word) | data_word;
  object_ptr->u32_58 = ((((field_value & 0xffffb1ff) | raw_word) | word) | data_word) | ((value->u8_36 & 1) << 9);
  status_value = FUN_776f_00160254(scale_f, ((void *) value) + 0x10);
  object_ptr->u32_3c = status_value;
  object_ptr->u32_58 = (object_ptr->u32_58 & 0xffffefff) | ((value->u8_a8 & 1) << 0xc);
  factor_f = (float) FUN_001a4b38(object2);
  weight_f = (float) FUN_001a4b50(object2);
  delta_f = (float) FUN_001a4b68(object2);
  time_f = (float) FUN_001a4b80(object2);
  object_ptr->f32_48 = factor_f;
  object_ptr->f32_50 = GenAddF(factor_f, delta_f);
  object_ptr->f32_54 = GenAddF(weight_f, time_f);
  object_ptr->f32_4c = weight_f;
  if (value->u8_38 == '\0')
  {
    FUN_afef_00249738(value->f32_b4, value->f32_b8, object_ptr);
  }
  else
  {
    result = FUN_00248ce8(object_ptr, value->u32_3c);
    object_ptr->u8_58 = result;
    object_ptr->u32_58 = object_ptr->u32_58 | 0x100;
  }
  if (FUN_001a4ce0(object2) == 0)
  {
    raw_word = object_ptr->u32_58 & 0xffffdfff;
    object_ptr->u32_58 = raw_word;
  }
  else
  {
    object_ptr->u32_58 = object_ptr->u32_58 | 0x2000;
    GT_LOAD_FN(Vcall_0017ff74_1, GT_LOAD_P(Vtable_0017ff74_object2, object2->ptr_0)->ptr_138)(object2, 1);
    value_f = object2->f32_144;
    raw_word = object_ptr->u32_58;
    object_ptr->f32_10 = object2->f32_140;
    object_ptr->f32_14 = value_f;
    value_f = object2->f32_14c;
    object_ptr->f32_18 = object2->f32_148;
    object_ptr->f32_1c = value_f;
  }
  object_ptr->u32_58 = (raw_word & 0xfffeffff) | ((value->u8_a9 & 1) << 0x10);
  return;
}
