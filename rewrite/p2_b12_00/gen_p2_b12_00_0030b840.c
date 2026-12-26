/* GT PSP EBOOT 0x0030b840 - leaf helper */
#include "p2_b12_00.h"
LocalView_p2_b12_00_0030b840_tmp *gen_p2_b12_00_0030b840(u32 value, u32 value2, Arg2Object_cd63f9 *object3, Arg3Object_ffa1c1 *object4, u8 value5)
{
  LocalView_p2_b12_00_0030b840_tmp *object_ptr;
  LocalView_p2_b12_00_0030b840_tmp2 *item_ptr;
  s32 word;
  u32 data_word;
  u32 field_value;
  (void) value;
  (void) value2;
  object_ptr = FUN_edc6_0030aa48(value, value2);
  if (object_ptr != 0)
  {
    item_ptr = (void *) GT_LOAD_FN(Vcall_0030b840_1, GT_LOAD_P(Vtable_0030b840_obj1, ((LocalView_p2_b12_00_0030b840_obj1 *) GT_LOAD_P(LocalView_p2_b12_00_0030b840_tmp2, object_ptr->ptr_54))->ptr_0)->ptr_8)(((LocalView_p2_b12_00_0030b840_obj1 *) GT_LOAD_P(LocalView_p2_b12_00_0030b840_tmp2, object_ptr->ptr_54)));
    item_ptr->u8_30 = 0;
    data_word = object3->u32_0;
    field_value = object3->u32_4;
    item_ptr->u8_14 = value5;
    item_ptr->u32_28 = data_word;
    item_ptr->u32_2c = field_value;
    object_ptr->u32_7c = 0;
    if (object4->s32_0 == 0)
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030b840_tmp2, object4->ptr_8);
    }
    else
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030b840_tmp2, object4->ptr_4);
      object_ptr->s32_6c = object4->s32_0;
      GT_STORE_P(object_ptr->ptr_70 , item_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030b840_tmp2, object4->ptr_8);
    }
    if (item_ptr != 0)
    {
      word = object4->s32_c;
      GT_STORE_P(object_ptr->ptr_74 , item_ptr);
      object_ptr->s32_78 = word;
    }
  }
  return object_ptr;
}
