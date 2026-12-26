/* GT PSP EBOOT 0x00352858 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00352858(Arg0Object_8e5fb2 *value, Arg1Object_a2a5bd *object2)
{
  Arg1Object_a2a5bd *object_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  u32 payload;
  u32 raw_value;
  u32 cell;
  u32 slot_value;
  u32 entry_value;
  u32 quantity;
  u32 number;
  u32 number_1;
  u32 number_2;
  object_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) (((void *) value) + (value->s32_d10 * 4))) + 0xd00))));
  word = object2->u32_0;
  bits = object2->u32_4;
  raw_value = object2->u32_8;
  quantity = object2->u32_c;
  data_word = object2->u32_10;
  code_word = object2->u32_14;
  cell = object2->u32_18;
  number = object2->u32_1c;
  field_value = object2->u32_20;
  token = object2->u32_24;
  slot_value = object2->u32_28;
  number_1 = object2->u32_2c;
  raw_word = object2->u32_30;
  payload = object2->u32_34;
  entry_value = object2->u32_38;
  number_2 = object2->u32_3c;
  value->u32_d18 = value->u32_d18 | value->u32_d20;
  value->u32_d1c = value->u32_d1c | value->u32_d24;
  object_ptr->u32_0 = word;
  object_ptr->u32_4 = bits;
  object_ptr->u32_8 = raw_value;
  object_ptr->u32_c = quantity;
  object_ptr->u32_10 = data_word;
  object_ptr->u32_14 = code_word;
  object_ptr->u32_18 = cell;
  object_ptr->u32_1c = number;
  object_ptr->u32_20 = field_value;
  object_ptr->u32_24 = token;
  object_ptr->u32_28 = slot_value;
  object_ptr->u32_2c = number_1;
  object_ptr->u32_30 = raw_word;
  object_ptr->u32_34 = payload;
  object_ptr->u32_38 = entry_value;
  object_ptr->u32_3c = number_2;
  return;
}
