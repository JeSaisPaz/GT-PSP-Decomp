/* GT PSP EBOOT 0x003f0814 - leaf helper */
#include "p2r6_b15_01.h"
void *p2r6_p2r6_b15_01_003f0814(Arg0Object_abda2e *value, void *value2)
{
  u32 *aux_ptr;
  s32 state;
  u32 word;
  LocalView_p2r6_b15_01_003f0814_tmp3 *object_ptr;
  LocalView_p2r6_b15_01_003f0814_tmp4 *item_ptr;
  s32 offset;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  item_ptr = GT_LOAD_P(LocalView_p2r6_b15_01_003f0814_tmp4, value->ptr_4);
  object_ptr = (LocalView_p2r6_b15_01_003f0814_tmp3 *) (((u8 *) value2) + 0x28);
  if ((((void *) object_ptr) != item_ptr) && ((state = ((s32) ((u32) ((((u8 *) item_ptr) - ((u8 *) object_ptr)) >> 3) * 0xcccccccdu)), 0 < state)))
  {
    offset = 0;
    item_ptr = value2;
    do
    {
      field_value = object_ptr->u32_c;
      data_word = object_ptr->u32_10;
      word = object_ptr->u32_8;
      bits = object_ptr->u32_14;
      raw_word = object_ptr->u32_18;
      code_word = object_ptr->u32_1c;
      item_ptr->u32_4 = object_ptr->u32_4;
      offset = offset + 1;
      item_ptr->u32_8 = word;
      item_ptr->u32_c = field_value;
      item_ptr->u32_10 = data_word;
      item_ptr->u32_14 = bits;
      item_ptr->u32_18 = raw_word;
      item_ptr->u32_1c = code_word;
      aux_ptr = ((void *) object_ptr) + 0x20;
      word = object_ptr->u32_24;
      object_ptr = ((void *) object_ptr) + 0x28;
      item_ptr->u32_20 = *aux_ptr;
      item_ptr->u32_24 = word;
      item_ptr = ((void *) item_ptr) + 0x28;
    }
    while (state != offset);
    item_ptr = GT_LOAD_P(LocalView_p2r6_b15_01_003f0814_tmp4, value->ptr_4);
  }
  GT_STORE_P(value->ptr_4 , ((void *) item_ptr) + (-40));
  GT_LOAD_FN(Vcall_003f0814_1, GT_LOAD_P(Vtable_003f0814_obj1, ((LocalView_p2r6_b15_01_003f0814_obj1 *) (((void *) item_ptr) + (-40)))->ptr_0)->ptr_0)(((void *) item_ptr) + (-40), 0, 0, 0, gt_u32_from_ptr(value));
  return value2;
}
