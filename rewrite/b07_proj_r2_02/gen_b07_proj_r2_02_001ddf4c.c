/* GT PSP EBOOT 0x001ddf4c - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001ddf4c(Arg0Object_37633f *value, Arg0Object_37633f *value2)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 *value_bytes = (u8 *) value;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  u8 payload;
  u8 raw_value;
  u8 cell;
  u32 slot_value;
  float value_f;
  FUN_00205f84(value, value2);
  if (value2 != 0)
  {
    FUN_6c6e_003815e0(((void *) value) + 0x1a4, ((void *) value2) + 0x1a4);
    FUN_6c6e_003815e0(((void *) value) + 0x1a8, ((void *) value2) + 0x1a8);
    FUN_6c6e_003815e0(((void *) value) + 0x1ac, ((void *) value2) + 0x1ac);
    slot_value = value->u32_1b0;
    word = value2->u32_1b0 & 2;
    value->u32_1b0 = (slot_value & 0xfffffffd) | word;
    data_word = value2->u32_1b0 & 4;
    value->u32_1b0 = ((slot_value & 0xfffffff9) | word) | data_word;
    field_value = value2->u32_1b0 & 8;
    value->u32_1b0 = (((slot_value & 0xfffffff1) | word) | data_word) | field_value;
    raw_word = value2->u32_1b0 & 0x10;
    value->u32_1b0 = ((((slot_value & 0xffffffe1) | word) | data_word) | field_value) | raw_word;
    bits = value2->u32_1b0 & 0x20;
    value->u32_1b0 = (((((slot_value & 0xffffffc1) | word) | data_word) | field_value) | raw_word) | bits;
    code_word = value2->u32_1b0 & 0x80;
    value->u32_1b0 = ((((((slot_value & 0xffffff41) | word) | data_word) | field_value) | raw_word) | bits) | code_word;
    token = value2->u32_1b0 & 0x100;
    value->u32_1b0 = (((((((slot_value & 0xfffffe41) | word) | data_word) | field_value) | raw_word) | bits) | code_word) | token;
    value->u32_1b0 = ((((((((slot_value & 0xfffffc41) | word) | data_word) | field_value) | raw_word) | bits) | code_word) | token) | (value2->u32_1b0 & 0x200);
    if (((Arg0Object_37633f *) (value_bytes + 0x1c0)) != ((Arg0Object_37633f *) (value2_bytes + 0x1c0)))
    {
      FUN_001601c4((Arg0Object_37633f *) (value_bytes + 0x1c0), (Arg0Object_37633f *) (value2_bytes + 0x1c0));
      value->u32_1d0 = value2->u32_1d0;
    }
    value_f = value2->f32_1e4;
    value->f32_1e0 = value2->f32_1e0;
    value->f32_1e4 = value_f;
    value->f32_1e8 = value2->f32_1e8;
    value->f32_1ec = value2->f32_1ec;
    value->f32_1f0 = value2->f32_1f0;
    value->f32_1f4 = value2->f32_1f4;
    value->f32_1f8 = value2->f32_1f8;
    value->f32_1fc = value2->f32_1fc;
    value->f32_200 = value2->f32_200;
    value->f32_204 = value2->f32_204;
    payload = value2->u8_208;
    raw_value = value2->u8_209;
    cell = value2->u8_20a;
    value->u8_20b = value2->u8_20b;
    value->u8_208 = payload;
    value->u8_209 = raw_value;
    value->u8_20a = cell;
  }
  return;
}
