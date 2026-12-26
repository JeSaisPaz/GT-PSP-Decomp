/* GT PSP EBOOT 0x00408a90 - leaf helper */
#include "p2r6_b16_00.h"
void *p2r6_p2r6_b16_00_00408a90(Arg0Object_9c2fd1 *value, void *value2)
{
  u32 word;
  LocalView_p2r6_b16_00_00408a90_tmp3 *object_ptr;
  LocalView_p2r6_b16_00_00408a90_tmp3 *item_ptr;
  s32 offset;
  s32 state;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  item_ptr = (LocalView_p2r6_b16_00_00408a90_tmp3 *) (((u8 *) value2) + 0x40);
  object_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_00408a90_tmp3, value->ptr_4);
  if ((item_ptr != object_ptr) && ((state = (((u8 *) object_ptr) - ((u8 *) item_ptr)) >> 6, 0 < state)))
  {
    offset = 0;
    object_ptr = value2;
    do
    {
      field_value = item_ptr->u32_c;
      data_word = item_ptr->u32_10;
      bits = item_ptr->u32_14;
      raw_word = item_ptr->u32_18;
      code_word = item_ptr->u32_1c;
      word = item_ptr->u32_4;
      object_ptr->u32_8 = item_ptr->u32_8;
      offset = offset + 1;
      object_ptr->u32_c = field_value;
      object_ptr->u32_10 = data_word;
      object_ptr->u32_14 = bits;
      object_ptr->u32_18 = raw_word;
      object_ptr->u32_1c = code_word;
      object_ptr->u32_4 = word;
      FUN_f2f9_001f7570(((void *) object_ptr) + 0x20, ((void *) item_ptr) + 0x20);
      FUN_f2f9_001f7570(((void *) object_ptr) + 0x30, ((void *) item_ptr) + 0x30);
      item_ptr = ((void *) item_ptr) + 0x40;
      object_ptr = ((void *) object_ptr) + 0x40;
    }
    while (state != offset);
    object_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_00408a90_tmp3, value->ptr_4);
  }
  GT_STORE_P(value->ptr_4 , (LocalView_p2r6_b16_00_00408a90_tmp3 *) (((u8 *) object_ptr) + (-0x40)));
  GT_LOAD_FN(Vcall_00408a90_1, GT_LOAD_P(Vtable_00408a90_obj1, ((LocalView_p2r6_b16_00_00408a90_obj1 *) (((u8 *) object_ptr) + (-0x40)))->ptr_0)->ptr_0)((LocalView_p2r6_b16_00_00408a90_obj1 *) (((u8 *) object_ptr) + (-0x40)));
  return value2;
}
