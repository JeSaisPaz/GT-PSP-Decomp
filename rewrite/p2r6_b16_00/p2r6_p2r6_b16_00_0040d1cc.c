/* GT PSP EBOOT 0x0040d1cc - leaf helper */
#include "p2r6_b16_00.h"
Arg1Object_4d5f1e *p2r6_p2r6_b16_00_0040d1cc(Arg0Object_437c29 *value, Arg1Object_4d5f1e *value2)
{
  s32 state;
  u32 word;
  u32 data_word;
  LocalView_p2r6_b16_00_0040d1cc_tmp4 *object_ptr;
  LocalView_p2r6_b16_00_0040d1cc_tmp5 *item_ptr;
  s32 offset;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  item_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_0040d1cc_tmp5, value->ptr_4);
  object_ptr = ((void *) value2) + 0x60;
  if ((((void *) object_ptr) != item_ptr) && ((state = ((s32) ((u32) ((((u8 *) item_ptr) - ((u8 *) object_ptr)) >> 5) * 0xaaaaaaabu)), 0 < state)))
  {
    offset = 0;
    word = value2->u32_64;
    item_ptr = (void *) value2;
    while (1)
    {
      data_word = object_ptr->u32_8;
      raw_word = object_ptr->u32_c;
      field_value = object_ptr->u32_10;
      code_word = object_ptr->u32_14;
      bits = object_ptr->u32_18;
      token = object_ptr->u32_1c;
      item_ptr->u32_4 = word;
      offset = offset + 1;
      item_ptr->u32_8 = data_word;
      item_ptr->u32_c = raw_word;
      item_ptr->u32_10 = field_value;
      item_ptr->u32_14 = code_word;
      item_ptr->u32_18 = bits;
      item_ptr->u32_1c = token;
      if ((((void *) item_ptr) + 0x20) != (((void *) object_ptr) + 0x20))
      {
        FUN_001601c4(((void *) item_ptr) + 0x20, ((void *) object_ptr) + 0x20);
        item_ptr->u32_30 = object_ptr->u32_30;
      }
      if ((((void *) item_ptr) + 0x40) != ((LocalView_p2r6_b16_00_0040d1cc_tmp4 *) (((u8 *) object_ptr) + 0x40)))
      {
        FUN_001601c4((LocalView_p2r6_b16_00_0040d1cc_tmp5 *) (((u8 *) item_ptr) + 0x40), (LocalView_p2r6_b16_00_0040d1cc_tmp4 *) (((u8 *) object_ptr) + 0x40));
        item_ptr->u32_50 = object_ptr->u32_50;
      }
      if (state == offset)
        break;
      word = object_ptr->u32_64;
      item_ptr = (LocalView_p2r6_b16_00_0040d1cc_tmp5 *) (((u8 *) item_ptr) + 0x60);
      object_ptr = (LocalView_p2r6_b16_00_0040d1cc_tmp4 *) (((u8 *) object_ptr) + 0x60);
    }

    item_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_0040d1cc_tmp5, value->ptr_4);
  }
  GT_STORE_P(value->ptr_4 , (LocalView_p2r6_b16_00_0040d1cc_tmp5 *) (((u8 *) item_ptr) + (-0x60)));
  GT_LOAD_FN(Vcall_0040d1cc_1, GT_LOAD_P(Vtable_0040d1cc_obj1, ((LocalView_p2r6_b16_00_0040d1cc_obj1 *) (((u8 *) item_ptr) + (-0x60)))->ptr_0)->ptr_0)((LocalView_p2r6_b16_00_0040d1cc_obj1 *) (((u8 *) item_ptr) + (-0x60)));
  return value2;
}
