/* GT PSP EBOOT 0x0017fe84 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017fe84(Arg0Object_37eda2 *value)
{
  u32 word;
  u32 data_word;
  LocalView_p2r2_b05_00_0017fe84_tmp3 *object_ptr;
  u8 result;
  u32 field_value;
  u32 raw_word;
  float value_f;
  object_ptr = (LocalView_p2r2_b05_00_0017fe84_tmp3 *) GT_LOAD_P(void, gen_ptr_004f28e8);
  FUN_0024957c(GT_LOAD_P(void, gen_ptr_004f28e8), GT_LOAD_P(s8, value->ptr_30));
  value_f = value->f32_bc;
  field_value = object_ptr->u32_58;
  object_ptr->f32_24 = value->f32_c0;
  object_ptr->f32_20 = value_f;
  object_ptr->f32_5c = value->f32_48;
  object_ptr->f32_60 = value->f32_70;
  object_ptr->f32_68 = value->f32_a0;
  object_ptr->f32_64 = value->f32_a4;
  raw_word = (value->u8_34 & 1) << 10;
  object_ptr->u32_58 = (field_value & 0xfffffbff) | raw_word;
  word = (value->u8_35 & 1) << 0xb;
  object_ptr->u32_58 = ((field_value & 0xfffff3ff) | raw_word) | word;
  data_word = (value->u8_39 & 1) << 0xe;
  object_ptr->u32_58 = (((field_value & 0xffffb3ff) | raw_word) | word) | data_word;
  object_ptr->u32_58 = ((((field_value & 0xffffb1ff) | raw_word) | word) | data_word) | ((value->u8_36 & 1) << 9);
  if (value->u8_38 == '\0')
  {
    FUN_afef_00249738(value->f32_b4, value->f32_b8, object_ptr);
    raw_word = object_ptr->u32_58;
  }
  else
  {
    result = FUN_00248ce8(object_ptr, value->u32_3c);
    object_ptr->u8_58 = result;
    raw_word = object_ptr->u32_58 | 0x100;
    object_ptr->u32_58 = raw_word;
  }
  object_ptr->u32_58 = (raw_word & 0xfffeffff) | ((value->u8_a9 & 1) << 0x10);
  return;
}
