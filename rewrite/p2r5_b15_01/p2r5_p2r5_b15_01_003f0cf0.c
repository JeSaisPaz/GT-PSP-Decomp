/* GT PSP EBOOT 0x003f0cf0 - leaf helper */
#include "p2r5_b15_01.h"
Arg0Object_e72599 *p2r5_p2r5_b15_01_003f0cf0(Arg0Object_e72599 *object, Arg1Object_e55eee *object2)
{
  Frame_003f0cf0 frame;
  u32 *aux_ptr;
  u32 word;
  s32 value;
  u32 offset;
  LocalView_p2r5_b15_01_003f0cf0_tmp4 *object_ptr;
  u32 delta;
  u8 *temp_ptr;
  LocalView_p2r5_b15_01_003f0cf0_tmp7 *item_ptr;
  u8 *call_ptr;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  if (((void *) object2) != object)
  {
    object_ptr = GT_LOAD_P(void, object->voidptr_0);
    call_ptr = GT_LOAD_P(void, object2->voidptr_4);
    item_ptr = GT_LOAD_P(LocalView_p2r5_b15_01_003f0cf0_tmp7, object2->ptr_0);
    value = (call_ptr - ((u8 *) item_ptr)) >> 3;
    delta = value * (-0x33333333);
    if (((u32) (((s32) ((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) object_ptr)) >> 3) * 0xcccccccdu)))) < delta)
    {
      object_ptr = FUN_00257c20(value * 8, 4);
      FUN_003f0c70(item_ptr, call_ptr, object_ptr, &frame.slot_30);
      FUN_fixc9b04e_003e1c0c(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(void, object->voidptr_4), frame.slot_2d);
      item_ptr = GT_LOAD_P(void, object->voidptr_0);
      if (item_ptr != 0)
      {
        thunk_FUN_2d65_00257c54(item_ptr, ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) item_ptr)) >> 3) << 3, 4);
      }
      GT_STORE_P(object->ptr_8 , ((void *) object_ptr) + (value * 8));
      GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
    }
    else
    {
      temp_ptr = GT_LOAD_P(void, object->voidptr_4);
      offset = ((s32) ((u32) ((temp_ptr - ((u8 *) object_ptr)) >> 3) * 0xcccccccdu));
      if (offset < delta)
      {
        if (0 < ((s32) offset))
        {
          delta = 0;
          do
          {
            field_value = item_ptr->u32_c;
            data_word = item_ptr->u32_10;
            word = item_ptr->u32_8;
            bits = item_ptr->u32_14;
            raw_word = item_ptr->u32_18;
            code_word = item_ptr->u32_1c;
            object_ptr->u32_4 = item_ptr->u32_4;
            delta = delta + 1;
            object_ptr->u32_8 = word;
            object_ptr->u32_c = field_value;
            object_ptr->u32_10 = data_word;
            object_ptr->u32_14 = bits;
            object_ptr->u32_18 = raw_word;
            object_ptr->u32_1c = code_word;
            aux_ptr = ((void *) item_ptr) + 0x20;
            word = item_ptr->u32_24;
            item_ptr = ((void *) item_ptr) + 0x28;
            object_ptr->u32_20 = *aux_ptr;
            object_ptr->u32_24 = word;
            object_ptr = ((void *) object_ptr) + 0x28;
          }
          while (offset != delta);
          item_ptr = GT_LOAD_P(LocalView_p2r5_b15_01_003f0cf0_tmp7, object2->ptr_0);
          call_ptr = GT_LOAD_P(void, object2->voidptr_4);
          object_ptr = GT_LOAD_P(void, object->voidptr_0);
          temp_ptr = GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_003f0c70(((void *) item_ptr) + ((temp_ptr - ((u8 *) object_ptr)) & 0xfffffff8U), call_ptr, temp_ptr, &frame.slot_2f);
      }
      else
      {
        offset = 0;
        if (0 < ((s32) delta))
        {
          do
          {
            field_value = item_ptr->u32_c;
            data_word = item_ptr->u32_10;
            word = item_ptr->u32_8;
            bits = item_ptr->u32_14;
            raw_word = item_ptr->u32_18;
            code_word = item_ptr->u32_1c;
            object_ptr->u32_4 = item_ptr->u32_4;
            offset = offset + 1;
            object_ptr->u32_8 = word;
            object_ptr->u32_c = field_value;
            object_ptr->u32_10 = data_word;
            object_ptr->u32_14 = bits;
            object_ptr->u32_18 = raw_word;
            object_ptr->u32_1c = code_word;
            aux_ptr = ((void *) item_ptr) + 0x20;
            word = item_ptr->u32_24;
            item_ptr = (LocalView_p2r5_b15_01_003f0cf0_tmp7 *) (((u8 *) item_ptr) + 0x28);
            object_ptr->u32_20 = *aux_ptr;
            object_ptr->u32_24 = word;
            object_ptr = (LocalView_p2r5_b15_01_003f0cf0_tmp4 *) (((u8 *) object_ptr) + 0x28);
          }
          while (delta != offset);
          temp_ptr = GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_003e193c(object_ptr, temp_ptr, &frame.slot_2e);
      }
    }
    object->s32_4 = object->s32_0 + (value * 8);
  }
  return object;
}
