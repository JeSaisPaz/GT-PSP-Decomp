/* GT PSP EBOOT 0x003bacf0 - leaf helper */
#include "p2r9g_b14_01.h"
Arg0Object_5282c4 *p2r9g_p2r9g_b14_01_003bacf0(Arg0Object_5282c4 *object, Arg1Object_55df19 *object2)
{
  Frame_003bacf0 frame;
  u32 offset;
  u32 word;
  LocalView_p2r9g_b14_01_003bacf0_tmp7 *object_ptr;
  u32 value;
  u8 *aux_ptr;
  u8 *temp_ptr;
  LocalView_p2r9g_b14_01_003bacf0_tmp7 *item_ptr;
  u32 delta;
  u32 state;
  if (((void *) object2) != object)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bacf0_tmp7, object2->ptr_0);
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    state = (temp_ptr - ((u8 *) item_ptr)) >> 4;
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) object_ptr)) >> 4)) < state)
    {
      aux_ptr = 0;
      object_ptr = 0;
      if (state != 0)
      {
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state << 4));
        object_ptr = (void *) FUN_91c7_00331da0(aux_ptr);
      }
      FUN_003bac68(item_ptr, temp_ptr, object_ptr, &frame.slot_30);
      FUN_fixc9b04e_003babe4(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(void, object->voidptr_4), frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_5ca4_00331254(object->s32_0);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
      GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      offset = (aux_ptr - ((u8 *) object_ptr)) >> 4;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          delta = 0;
          do
          {
            FUN_003917d8(object_ptr, item_ptr);
            word = item_ptr->u32_8;
            value = item_ptr->u32_c;
            delta = delta + 1;
            object_ptr->u32_4 = item_ptr->u32_4;
            item_ptr = ((void *) item_ptr) + 0x10;
            object_ptr->u32_8 = word;
            object_ptr->u32_c = value;
            object_ptr = ((void *) object_ptr) + 0x10;
          }
          while (offset != delta);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bacf0_tmp7, object2->ptr_0);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
          object_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_003bac68(((void *) item_ptr) + ((aux_ptr - ((u8 *) object_ptr)) & 0xfffffff0U), temp_ptr, aux_ptr, &frame.slot_2f);
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state << 4));
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            FUN_003917d8(object_ptr, item_ptr);
            word = item_ptr->u32_8;
            value = item_ptr->u32_c;
            offset = offset + 1;
            object_ptr->u32_4 = item_ptr->u32_4;
            item_ptr = ((void *) item_ptr) + 0x10;
            object_ptr->u32_8 = word;
            object_ptr->u32_c = value;
            object_ptr = ((void *) object_ptr) + 0x10;
          }
          while (state != offset);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_003ba6f0(object_ptr, aux_ptr, &frame.slot_2e);
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (state << 4));
      }
    }
    GT_STORE_P(object->ptr_4 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
  }
  return object;
}
