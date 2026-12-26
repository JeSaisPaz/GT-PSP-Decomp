/* GT PSP EBOOT 0x0017fce8 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017fce8(float fvalue, float fvalue2, float fvalue3, float fvalue4, Arg4Object_7e112d *value5, void *value6, u32 value7)
{
  u32 word;
  u32 value;
  u32 data_word;
  u8 field_value;
  LocalView_p2r2_b05_00_0017fce8_tmp4 *object_ptr;
  u8 result;
  u32 raw_word;
  u32 bits;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  object_ptr = (LocalView_p2r2_b05_00_0017fce8_tmp4 *) GT_LOAD_P(void, gen_ptr_004f28e8);
  fvalue4 = GenAddF(fvalue2, fvalue4);
  FUN_0024957c(GT_LOAD_P(void, gen_ptr_004f28e8), GT_LOAD_P(s8, value5->ptr_30));
  bits = value5->u32_c0;
  object_ptr->u32_20 = value5->u32_bc;
  object_ptr->u32_24 = bits;
  object_ptr->u32_5c = value5->u32_48;
  call_result = FUN_776f_00160254(1.0f, ((void *) value5) + 0x50);
  object_ptr->u32_40 = call_result;
  object_ptr->u32_60 = value5->u32_70;
  out_value = FUN_776f_00160254(1.0f, ((void *) value5) + 0x80);
  object_ptr->u32_44 = out_value;
  raw_word = object_ptr->u32_58;
  object_ptr->u32_68 = value5->u32_a0;
  object_ptr->u32_64 = value5->u32_a4;
  word = (value5->u8_34 & 1) << 10;
  object_ptr->u32_58 = (raw_word & 0xfffffbff) | word;
  value = (value5->u8_35 & 1) << 0xb;
  object_ptr->u32_58 = ((raw_word & 0xfffff3ff) | word) | value;
  data_word = (value5->u8_39 & 1) << 0xe;
  object_ptr->u32_58 = (((raw_word & 0xffffb3ff) | word) | value) | data_word;
  object_ptr->u32_58 = ((((raw_word & 0xffffb1ff) | word) | value) | data_word) | ((value5->u8_36 & 1) << 9);
  status_value = FUN_776f_00160254(1.0f, ((void *) value5) + 0x10);
  object_ptr->u32_3c = status_value;
  field_value = value5->u8_a8;
  object_ptr->f32_50 = GenAddF(fvalue, fvalue3);
  object_ptr->u32_58 = (object_ptr->u32_58 & 0xffffefff) | ((field_value & 1) << 0xc);
  object_ptr->f32_54 = fvalue4;
  object_ptr->f32_48 = fvalue;
  object_ptr->f32_4c = fvalue2;
  FUN_00248f58(object_ptr, 1);
  result = FUN_00248ce8(object_ptr, value7);
  object_ptr->u8_58 = result;
  object_ptr->u32_58 = object_ptr->u32_58 | 0x100;
  FUN_0024979c(object_ptr, value6, 0, 0, 0);
  object_ptr->u32_58 = (object_ptr->u32_58 & 0xfffeffff) | ((value5->u8_a9 & 1) << 0x10);
  return;
}
