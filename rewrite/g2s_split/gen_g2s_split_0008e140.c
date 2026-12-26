/* GT PSP EBOOT 0x0008e140 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0008e140(Arg0Object_d08213 *value)
{
  u8 word;
  LocalView_g2s_split_0008e140_tmp *object_ptr;
  LocalView_g2s_split_0008e140_ptr *item_ptr;
  u32 data_word;
  s32 offset;
  u32 field_value;
  s32 delta;
  void *aux_ptr;
  aux_ptr = ((void *) value) + 8;
  FUN_0008c068(aux_ptr);
  object_ptr = (void *) FUN_0008b548(aux_ptr);
  delta = 0;
  while (1)
  {
    data_word = object_ptr->u32_d8;
    offset = delta * 0x20;
    word = ((s32) ((((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18))) <= delta;
    delta = delta + 1;
    if (word)
      break;
    data_word = object_ptr->u32_dc;
    item_ptr = (LocalView_g2s_split_0008e140_ptr *) ((__INTPTR_TYPE__) (offset + ((((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18))));
    field_value = item_ptr->u32_8;
    data_word = item_ptr->u32_0;
    FUN_0009d3f4(value->u32_90, (((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18), (((field_value << 0x18) | (((field_value >> 8) & 0xff) << 0x10)) | (((field_value >> 0x10) & 0xff) << 8)) | (field_value >> 0x18));
  }

  FUN_0008c554(aux_ptr);
  return;
}
