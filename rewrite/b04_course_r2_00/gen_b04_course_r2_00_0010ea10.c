/* GT PSP EBOOT 0x0010ea10 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010ea10(Arg0Object_e0f5cb *value)
{
  u8 *value_bytes = (u8 *) value;
  u8 word;
  s32 offset;
  LocalView_b04_course_r2_00_0010ea10_ptr *object_ptr;
  thunk_FUN_003304b0(value);
  value->u8_2e = 0xff;
  value->u8_28 = 0;
  value->u8_2b = 0;
  value->u8_29 = 0;
  value->u8_2c = 0;
  value->u8_2d = 0;
  value->u8_2f = 0;
  value->u8_30 = 0;
  value->u8_31 = 0;
  value->u32_34 = 0;
  value->u32_38 = 0;
  value->u32_3c = 0;
  value->u32_40 = 0;
  FUN_002b5284(((void *) value) + 0x44);
  FUN_002b5284(((void *) value) + 0x68);
  FUN_002b5284(((void *) value) + 0x8c);
  FUN_002b5284(((void *) value) + 0xb0);
  value->u32_d4 = 0;
  value->u32_d8 = 0;
  value->u32_dc = 0;
  value->u32_e0 = 0;
  value->u32_e4 = 0;
  value->u32_e8 = 0;
  value->u32_ec = 0;
  value->u32_f0 = 0;
  value->u32_f4 = 0;
  value->u32_f8 = 0;
  value->u32_fc = 0;
  value->u32_100 = 0;
  value->u32_104 = 0;
  value->u32_108 = 0;
  value->u32_10c = 0;
  value->u32_110 = 0;
  value->f32_114 = GenBitsF32((u32) 0x3f800000);
  value->f32_118 = GenBitsF32((u32) 0x3f800000);
  FUN_0010d56c(0.0f, ((void *) value) + 0x120);
  FUN_0010d56c(0.0f, ((void *) value) + 0x138);
  FUN_0010d56c(0.0f, (Arg0Object_e0f5cb *) (value_bytes + 0x150));
  FUN_0010d56c(0.0f, (Arg0Object_e0f5cb *) (value_bytes + 0x168));
  FUN_0010d56c(0.0f, (Arg0Object_e0f5cb *) (value_bytes + 0x180));
  value->f32_1a8 = GenBitsF32((u32) 0x3f800000);
  value->u32_198 = 0;
  value->u32_19c = 0;
  value->u32_1a0 = 0;
  value->u32_1a4 = 0;
  value->u8_1ac = 0;
  offset = 0x7f;
  do
  {
    word = offset != 0;
    offset = offset + (-1);
  }
  while (word);
  value->f32_7b0 = GenBitsF32((u32) 0x3f800000);
  offset = 4;
  object_ptr = (void *) (value_bytes + 0x800);
  value->u32_7b4 = 0;
  value->u32_7bc = 0;
  value->u32_7b8 = 0;
  value->u32_7c0 = 0;
  value->u32_7c8 = 0;
  value->u32_7c4 = 0;
  value->u32_7cc = 0;
  value->u32_7d4 = 0;
  value->u32_7d0 = 0;
  value->u32_7d8 = 0;
  value->u32_7e0 = 0;
  value->u32_7dc = 0;
  value->u32_7e4 = 0;
  value->u32_7ec = 0;
  value->u32_7e8 = 0;
  value->u32_7f0 = 0;
  value->u32_7f8 = 0;
  value->u32_7f4 = 0;
  do
  {
    offset = offset + (-1);
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    object_ptr->u32_10 = 0;
    object_ptr->u32_14 = 0;
    object_ptr->u32_20 = 0;
    object_ptr->u32_24 = 0;
    object_ptr->u32_c = 0;
    object_ptr->u32_18 = 0;
    object_ptr->u32_1c = 0;
    object_ptr->u32_28 = 0;
    object_ptr->u32_2c = 0;
    object_ptr->u32_30 = 0;
    object_ptr->u32_34 = 0;
    object_ptr = (LocalView_b04_course_r2_00_0010ea10_ptr *) (((u8 *) object_ptr) + 64);
  }
  while (offset != 0);
  value->u32_11c = 0;
  return;
}
