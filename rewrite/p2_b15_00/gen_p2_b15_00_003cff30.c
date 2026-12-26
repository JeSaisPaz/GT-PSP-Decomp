/* GT PSP EBOOT 0x003cff30 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003cff30(Arg0Object_f3448d *object, u32 value2, u32 value3_word, u32 value4, Arg4Object_1180e7 *object5, u32 value6)
{
  u8 value3 = (u8) value3_word;
  u32 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  (void) value4;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c14e0);
  object->u32_4 = value2;
  raw_word = object5->u32_10;
  word = object5->u32_0;
  value = object5->u32_4;
  data_word = object5->u32_8;
  field_value = object5->u32_c;
  object->u8_24 = value3;
  object->u8_25 = 0;
  object->u32_c = word;
  object->u32_10 = value;
  object->u32_14 = data_word;
  object->u32_18 = field_value;
  object->u32_1c = raw_word;
  object->u32_20 = value6;
  object->u32_24 = (object->u32_24 & 0xfffdffff) | 0x10000;
  object->u32_28 = 0;
  return;
}
