/* GT PSP EBOOT 0x00408ecc - leaf helper */
#include "p2r9g_b16_00.h"
Arg0Object_233906 *p2r9g_p2r9g_b16_00_00408ecc(Arg0Object_233906 *object, Arg1Object_520799 *object2)
{
  Frame_00408ecc frame;
  u32 offset;
  u32 word;
  LocalView_p2r9g_b16_00_00408ecc_tmp5 *object_ptr;
  u8 *aux_ptr;
  LocalView_p2r9g_b16_00_00408ecc_tmp5 *item_ptr;
  u8 *temp_ptr;
  u32 delta;
  u32 state;
  u32 value;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  if (((void *) object2) != object)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00408ecc_tmp5, object2->ptr_0);
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    state = (temp_ptr - ((u8 *) item_ptr)) >> 6;
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) object_ptr)) >> 6)) < state)
    {
      aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state * 0x40));
      object_ptr = (void *) FUN_9d48_00257c20(aux_ptr, 4);
      FUN_00408e08(item_ptr, temp_ptr, object_ptr, &frame.slot_30);
      FUN_fixc9b04e_003e1b74(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(void, object->voidptr_4), frame.slot_2d);
      item_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      if (item_ptr != 0)
      {
        thunk_FUN_2d65_00257c54(item_ptr, ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) item_ptr)) >> 6) << 6, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
      GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      offset = (aux_ptr - ((u8 *) object_ptr)) >> 6;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          delta = 0;
          do
          {
            data_word = item_ptr->u32_c;
            value = item_ptr->u32_10;
            raw_word = item_ptr->u32_14;
            field_value = item_ptr->u32_18;
            bits = item_ptr->u32_1c;
            word = item_ptr->u32_4;
            object_ptr->u32_8 = item_ptr->u32_8;
            delta = delta + 1;
            object_ptr->u32_c = data_word;
            object_ptr->u32_10 = value;
            object_ptr->u32_14 = raw_word;
            object_ptr->u32_18 = field_value;
            object_ptr->u32_1c = bits;
            object_ptr->u32_4 = word;
            FUN_001f7570(((void *) object_ptr) + 0x20, ((void *) item_ptr) + 0x20);
            FUN_001f7570(((void *) object_ptr) + 0x30, ((void *) item_ptr) + 0x30);
            item_ptr = ((void *) item_ptr) + 0x40;
            object_ptr = (LocalView_p2r9g_b16_00_00408ecc_tmp5 *) (((u8 *) object_ptr) + 0x40);
          }
          while (offset != delta);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00408ecc_tmp5, object2->ptr_0);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_00408e08((LocalView_p2r9g_b16_00_00408ecc_tmp5 *) (((u8 *) item_ptr) + ((aux_ptr - ((u8 *) object_ptr)) & 0xffffffc0U)), temp_ptr, aux_ptr, &frame.slot_2f);
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state << 6));
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            data_word = item_ptr->u32_c;
            value = item_ptr->u32_10;
            raw_word = item_ptr->u32_14;
            field_value = item_ptr->u32_18;
            bits = item_ptr->u32_1c;
            word = item_ptr->u32_4;
            object_ptr->u32_8 = item_ptr->u32_8;
            offset = offset + 1;
            object_ptr->u32_c = data_word;
            object_ptr->u32_10 = value;
            object_ptr->u32_14 = raw_word;
            object_ptr->u32_18 = field_value;
            object_ptr->u32_1c = bits;
            object_ptr->u32_4 = word;
            FUN_001f7570((LocalView_p2r9g_b16_00_00408ecc_tmp5 *) (((u8 *) object_ptr) + 0x20), (LocalView_p2r9g_b16_00_00408ecc_tmp5 *) (((u8 *) item_ptr) + 0x20));
            FUN_001f7570((LocalView_p2r9g_b16_00_00408ecc_tmp5 *) (((u8 *) object_ptr) + 0x30), (LocalView_p2r9g_b16_00_00408ecc_tmp5 *) (((u8 *) item_ptr) + 0x30));
            item_ptr = (LocalView_p2r9g_b16_00_00408ecc_tmp5 *) (((u8 *) item_ptr) + 0x40);
            object_ptr = ((void *) object_ptr) + 0x40;
          }
          while (state != offset);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_003e1988(object_ptr, aux_ptr, &frame.slot_2e);
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state << 6));
      }
    }
    GT_STORE_P(object->ptr_4 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object->voidptr_0))) + ((u32) ((__UINTPTR_TYPE__) aux_ptr)))));
  }
  return object;
}
