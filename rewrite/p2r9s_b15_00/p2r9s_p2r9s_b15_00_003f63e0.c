/* GT PSP EBOOT 0x003f63e0 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003f63e0(u32 *object, u32 *object2, void *value3, void *value4, s32 value5, u32 *object6, s32 value7)
{
  Frame_003f63e0 frame;
  LocalView_p2r9s_b15_00_003f63e0_ptr2 *object_ptr;
  LocalView_p2r9s_b15_00_003f63e0_ptr2 *item_ptr;
  u32 word;
  s32 offset;
  void *aux_ptr;
  while ((value5 < ((s32) ((__INTPTR_TYPE__) value4))) || (value7 < ((s32) ((__INTPTR_TYPE__) value4))))
  {
    if (value5 <= value7)
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (((u8 *) value3) - ((u8 *) object2)) >> 3));
      object_ptr = (void *) object6;
      if (0 < ((s32) ((__INTPTR_TYPE__) aux_ptr)))
      {
        offset = 0;
        item_ptr = (void *) object2;
        do
        {
          word = item_ptr->u32_4;
          offset = offset + 1;
          object_ptr->u32_0 = item_ptr->u32_0;
          item_ptr = ((void *) item_ptr) + 8;
          object_ptr->u32_4 = word;
          object_ptr = ((void *) object_ptr) + 8;
        }
        while (((u32) ((__UINTPTR_TYPE__) aux_ptr)) != ((u32) offset));
      }
      FUN_003f5c34(object, object2, object6, object_ptr, value3);
      return;
    }
    if (value5 < ((s32) ((__INTPTR_TYPE__) value4)))
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value4)) / 2));
      object_ptr = (LocalView_p2r9s_b15_00_003f63e0_ptr2 *) (((u8 *) object) + ((((s32) ((__INTPTR_TYPE__) aux_ptr)) * 2) * 4));
      GT_STORE_P(frame.slot_40 , (void *) FUN_003f6370(object2, value3, object_ptr));
      offset = (((u8 *) GT_LOAD_P(LocalView_p2r9s_b15_00_003f63e0_ptr2, frame.slot_40)) - ((u8 *) object2)) >> 3;
    }
    else
    {
      offset = value5 / 2;
      GT_STORE_P(frame.slot_40 , (void *) (((u8 *) object2) + ((offset * 2) * 4)));
      object_ptr = (void *) FUN_003f6300(object, object2, GT_LOAD_P(LocalView_p2r9s_b15_00_003f63e0_ptr2, frame.slot_40));
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) object)) >> 3));
    }
    value4 = (void *) ((__INTPTR_TYPE__) (((u8 *) value4) - ((u8 *) aux_ptr)));
    item_ptr = (void *) FUN_003f6134(object_ptr, object2, GT_LOAD_P(LocalView_p2r9s_b15_00_003f63e0_ptr2, frame.slot_40), value4, offset, object6, value7);
    p2r9s_p2r9s_b15_00_003f63e0(object, (void *) object_ptr, (void *) item_ptr, aux_ptr, offset, object6, value7);
    value5 = value5 - offset;
    object = (void *) item_ptr;
    object2 = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003f63e0_ptr2, frame.slot_40);
  }

  aux_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) object2) - ((u8 *) object)) >> 3));
  object_ptr = (void *) object6;
  if (0 < ((s32) ((__INTPTR_TYPE__) aux_ptr)))
  {
    offset = 0;
    item_ptr = (void *) object;
    do
    {
      word = item_ptr->u32_4;
      offset = offset + 1;
      object_ptr->u32_0 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 8;
      object_ptr->u32_4 = word;
      object_ptr = ((void *) object_ptr) + 8;
    }
    while (((u32) offset) != ((u32) ((__UINTPTR_TYPE__) aux_ptr)));
  }
  FUN_003f5dbc(object6, object_ptr, object2, value3, object);
  return;
}
