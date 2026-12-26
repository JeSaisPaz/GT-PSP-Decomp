/* GT PSP EBOOT 0x00350d28 - leaf helper */
#include "p2r9s_b13_00.h"
LocalView_p2r9s_b13_00_00350d28_ptr6 *p2r9s_p2r9s_b13_00_00350d28(Arg0Object_a0a6e3 *value, Arg1Object_a6d884 *object2)
{
  u32 *aux_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_p2r9s_b13_00_00350d28_tmp4 *object_ptr;
  LocalView_p2r9s_b13_00_00350d28_ptr2 *item_ptr;
  LocalView_p2r9s_b13_00_00350d28_ptr3 *node_ptr;
  LocalView_p2r9s_b13_00_00350d28_ptr3 *record_ptr;
  u32 offset;
  u32 *temp_ptr;
  LocalView_p2r9s_b13_00_00350d28_ptr6 *owner_ptr;
  s32 delta;
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00350d28_ptr6, object2->ptr_0);
  delta = object2->u32_8;
  if ((value->s32_4 == 0) || (value->u32_8 < 2))
  {
    object2->u32_10 = 0;
  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_10);
    if (item_ptr != 0)
    {
      if (GT_LOAD_P(void, item_ptr->voidptr_0) == object2)
      {
        item_ptr->u32_c = value->u32_8;
        return (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
      }
      object2->u32_10 = 0;
    }
    if (499 < gen_data_00568de8)
    {
      return owner_ptr;
    }
    object_ptr = (void *) FUN_00350984(value, object2, delta);
    if (object_ptr != 0)
    {
      temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00350d28_ptr6, object_ptr->ptr_4);
      object_ptr->u32_c = value->u32_8;
      GT_STORE_P(object2->ptr_10 , (void *) ((void *) object_ptr));
      item_ptr = (void *) temp_ptr;
      for (; 0 < delta; delta = delta + (-0x40))
      {
        GenCacheOp(0x18, item_ptr);
        word = owner_ptr->u32_4;
        data_word = owner_ptr->u32_8;
        field_value = owner_ptr->u32_c;
        item_ptr->u32_0 = owner_ptr->u32_0;
        item_ptr->u32_4 = word;
        item_ptr->u32_8 = data_word;
        item_ptr->u32_c = field_value;
        word = owner_ptr->u32_14;
        data_word = owner_ptr->u32_18;
        field_value = owner_ptr->u32_1c;
        item_ptr->u32_10 = owner_ptr->u32_10;
        item_ptr->u32_14 = word;
        item_ptr->u32_18 = data_word;
        item_ptr->u32_1c = field_value;
        word = owner_ptr->u32_24;
        data_word = owner_ptr->u32_28;
        field_value = owner_ptr->u32_2c;
        item_ptr->u32_20 = owner_ptr->u32_20;
        item_ptr->u32_24 = word;
        item_ptr->u32_28 = data_word;
        item_ptr->u32_2c = field_value;
        aux_ptr = ((void *) owner_ptr) + 0x30;
        word = owner_ptr->u32_34;
        data_word = owner_ptr->u32_38;
        field_value = owner_ptr->u32_3c;
        owner_ptr = ((void *) owner_ptr) + 0x40;
        item_ptr->u32_30 = *aux_ptr;
        item_ptr->u32_34 = word;
        item_ptr->u32_38 = data_word;
        item_ptr->u32_3c = field_value;
        item_ptr = ((void *) item_ptr) + 0x40;
      }

      offset = (u32) object2->u16_c;
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00350d28_ptr3, object2->ptr_4);
      if (offset != 0)
      {
        delta = 0;
        do
        {
          delta = delta + 1;
          if (((s8) node_ptr->u32_0) == '\0')
          {
            offset = node_ptr->u32_4;
            record_ptr = (LocalView_p2r9s_b13_00_00350d28_ptr3 *) (((u8 *) temp_ptr) + (node_ptr->u32_0 >> 8));
            record_ptr->u32_4 = ((offset + ((s32) ((__INTPTR_TYPE__) temp_ptr))) & 0xffffff) | 0x1000000;
            record_ptr->u32_0 = (((offset + ((s32) ((__INTPTR_TYPE__) temp_ptr))) >> 0x18) << 0x10) | 0x10000000;
            offset = (u32) object2->u16_c;
          }
          node_ptr = ((void *) node_ptr) + 8;
        }
        while (delta < ((s32) offset));
      }
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00350d28_ptr6, object_ptr->ptr_4);
    }
  }
  return owner_ptr;
}
