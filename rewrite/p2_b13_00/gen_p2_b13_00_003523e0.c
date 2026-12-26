/* GT PSP EBOOT 0x003523e0 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_003523e0(Arg0Object_8e5fb2 *value)
{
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
  LocalView_p2_b13_00_003523e0_ptr *object_ptr;
  object_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) (((void *) value) + (value->s32_d10 * 4))) + 0xd00))));
  word = object_ptr->u32_0;
  bits = object_ptr->u32_4;
  raw_value = object_ptr->u32_8;
  quantity = object_ptr->u32_c;
  data_word = object_ptr->u32_10;
  code_word = object_ptr->u32_14;
  cell = object_ptr->u32_18;
  number = object_ptr->u32_1c;
  field_value = object_ptr->u32_20;
  token = object_ptr->u32_24;
  slot_value = object_ptr->u32_28;
  number_1 = object_ptr->u32_2c;
  raw_word = object_ptr->u32_30;
  payload = object_ptr->u32_34;
  entry_value = object_ptr->u32_38;
  number_2 = object_ptr->u32_3c;
  value->u32_d18 = value->u32_d18 | value->u32_d20;
  value->u32_d1c = value->u32_d1c | value->u32_d24;
  object_ptr->u32_0 = word;
  object_ptr->u32_4 = data_word;
  object_ptr->u32_8 = field_value;
  object_ptr->u32_c = raw_word;
  object_ptr->u32_10 = bits;
  object_ptr->u32_14 = code_word;
  object_ptr->u32_18 = token;
  object_ptr->u32_1c = payload;
  object_ptr->u32_20 = raw_value;
  object_ptr->u32_24 = cell;
  object_ptr->u32_28 = slot_value;
  object_ptr->u32_2c = entry_value;
  object_ptr->u32_30 = quantity;
  object_ptr->u32_34 = number;
  object_ptr->u32_38 = number_1;
  object_ptr->u32_3c = number_2;
  return;
}
