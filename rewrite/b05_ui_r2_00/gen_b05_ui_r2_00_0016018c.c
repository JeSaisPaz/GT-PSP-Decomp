/* GT PSP EBOOT 0x0016018c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_0016018c(Arg0Object_b293d0 *object, Arg0Object_b293d0 *object2)
{
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  data_word = gen_data_004875b0;
  value = gen_data_004875ac;
  word = gen_data_004875a8;
  object->u32_0 = gen_data_004875a4;
  object->u32_4 = word;
  object->u32_8 = value;
  object->u32_c = data_word;
  bits = object2->u32_4;
  raw_word = object2->u32_8;
  field_value = object2->u32_c;
  object->u32_0 = object2->u32_0;
  object->u32_4 = bits;
  object->u32_8 = raw_word;
  object->u32_c = field_value;
  return;
}
