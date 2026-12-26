/* GT PSP EBOOT 0x0040a654 - leaf helper */
#include "p2r9g_b16_00.h"
Arg0Object_aaebbb *p2r9g_p2r9g_b16_00_0040a654(Arg0Object_aaebbb *object, Arg1Object_f5b672 *object2)
{
  Frame_0040a654 frame;
  u32 offset;
  LocalView_p2r9g_b16_00_0040a654_tmp2 *object_ptr;
  u8 *aux_ptr;
  LocalView_p2r9g_b16_00_0040a654_tmp2 *item_ptr;
  u8 *temp_ptr;
  u32 delta;
  u32 state;
  if (((void *) object2) != object)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_0040a654_tmp2, object2->ptr_0);
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    state = (temp_ptr - ((u8 *) item_ptr)) >> 5;
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) object_ptr)) >> 5)) < state)
    {
      aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state * 0x20));
      object_ptr = (void *) fn_str_pdi_ablock_00331840(0x10, aux_ptr);
      FUN_004097f8(item_ptr, temp_ptr, object_ptr, &frame.slot_30);
      FUN_003e1888(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_00331254(object->s32_0);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
      GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      offset = (aux_ptr - ((u8 *) object_ptr)) >> 5;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          delta = 0;
          do
          {
            delta = delta + 1;
            if (item_ptr != object_ptr)
            {
              FUN_6c6e_001601c4(object_ptr, item_ptr);
              object_ptr->u32_10 = item_ptr->u32_10;
            }
            item_ptr = ((void *) item_ptr) + 0x20;
            object_ptr = ((void *) object_ptr) + 0x20;
          }
          while (delta != offset);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_0040a654_tmp2, object2->ptr_0);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_004097f8(((void *) item_ptr) + ((aux_ptr - ((u8 *) object_ptr)) & 0xffffffe0U), temp_ptr, aux_ptr, &frame.slot_2f);
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state << 5));
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            offset = offset + 1;
            if (item_ptr != object_ptr)
            {
              FUN_6c6e_001601c4(object_ptr, item_ptr);
              object_ptr->u32_10 = item_ptr->u32_10;
            }
            item_ptr = ((void *) item_ptr) + 0x20;
            object_ptr = ((void *) object_ptr) + 0x20;
          }
          while (state != offset);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_00409870(object_ptr, aux_ptr, &frame.slot_2e);
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state << 5));
      }
    }
    GT_STORE_P(object->ptr_4 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
  }
  return object;
}
