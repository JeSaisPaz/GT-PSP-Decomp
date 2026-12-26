/* GT PSP EBOOT 0x00215ae4 - leaf helper */
#include "p2r2_b08_00.h"
Arg0Object_6b3c18 *gen_p2r2_b08_00_00215ae4(Arg0Object_6b3c18 *value, Arg1Object_c5a932 *value2)
{
  u8 word;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  float value_f;
  u32 payload;
  u8 raw_value;
  u32 cell;
  FUN_6c6e_003815e0(((void *) value) + 4, ((void *) value2) + 4);
  bits = value2->u32_c;
  word = value2->u8_14;
  data_word = value2->u8_15;
  field_value = value2->u8_16;
  code_word = value2->u32_20;
  raw_word = value2->u8_17;
  value_f = value2->f32_18;
  token = value2->u32_1c;
  value->u32_8 = value2->u32_8;
  value->u32_c = bits;
  value->u8_14 = word;
  value->u8_15 = data_word;
  value->u8_16 = field_value;
  value->u32_20 = code_word;
  value->u8_17 = raw_word;
  value->f32_18 = value_f;
  value->u32_1c = token;
  if ((((void *) value) + 0x24) != (&value2->u32_24))
  {
    FUN_00257ad8(((void *) value) + 0x24, value2->u32_24);
  }
  payload = value2->u32_2c;
  cell = value2->u32_30;
  raw_value = value2->u8_34;
  value->u32_28 = value2->u32_28;
  value->u32_2c = payload;
  value->u32_30 = cell;
  value->u8_34 = raw_value;
  return value;
}
