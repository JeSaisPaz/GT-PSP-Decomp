/* GT PSP EBOOT 0x000fb228 - leaf helper */
#include "p2r9g_b03_00.h"
u32 fn_s_000fb228(Arg0Object_2606ce *object, void *value2)
{
  Frame_000fb228 frame;
  LocalView_p2r9g_b03_00_000fb228_tmp *object_ptr;
  LocalView_p2r9g_b03_00_000fb228_ptr *item_ptr;
  u32 result;
  u32 *aux_ptr;
  LocalView_p2r9g_b03_00_000fb228_tmp3 *node_ptr;
  LocalView_p2r9g_b03_00_000fb228_ptr3 *record_ptr;
  LocalView_p2r9g_b03_00_000fb228_tmp4 *owner_ptr;
  LocalView_p2r9g_b03_00_000fb228_ptr4 *target_ptr;
  LocalView_p2r9g_b03_00_000fb228_ptr5 *slot_ptr;
  LocalView_p2r9g_b03_00_000fb228_ptr6 *entry_ptr;
  s32 *temp_ptr;
  s32 state;
  temp_ptr = ((void *) object) + 0x10;
  FUN_003304e0(temp_ptr);
  if ((object->u8_b == '\0') || (object->u8_a != '\0'))
  {
    return FUN_0033057c(temp_ptr);
  }
  frame.slot_300 = 4;
  object->u8_a = 1;
  frame.slot_2fc = FUN_00331f60(value2);
  aux_ptr = &frame.slot_2fc;
  if (3 < frame.slot_2fc)
  {
    aux_ptr = &frame.slot_300;
  }
  frame.slot_2fc = *aux_ptr;
  FUN_00375a88(frame.slot_2f4, value2, frame.slot_2fc);
  frame.slot_2f4[frame.slot_2fc] = 0;
  FUN_00333640(frame.slot_2c4, gen_str_0049d228, frame.slot_2f4);
  FUN_00333640(frame.slot_284, gen_str_0049d234, frame.slot_2f4);
  FUN_00333640(frame.slot_244, gen_str_0049d240, frame.slot_2f4);
  FUN_0033367c(frame.slot_204, 0x40, gen_str_0049d24c, value2);
  state = FUN_00331fd8(frame.slot_204, (LocalView_p2r9g_b03_00_NestedView_000fb228_3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0)) + 0x44));
  if (state == 0)
  {
    object->u8_8 = 1;
  }
  else
  {
    if (((s8) object->u8_c) != '\0')
    {
      FUN_000fa6bc(object);
    }
    object->u8_9 = 1;
    object->u8_8 = 0;
    FUN_0030ac60(frame.slot_140, frame.slot_2c4);
    item_ptr = (void *) frame.slot_180;
    slot_ptr = (void *) frame.slot_140;
    do
    {
      entry_ptr = (void *) slot_ptr;
      target_ptr = (void *) item_ptr;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, entry_ptr->ptr_4);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_8);
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp4, entry_ptr->ptr_c);
      target_ptr->s32_0 = entry_ptr->s32_0;
      slot_ptr = ((void *) entry_ptr) + 0x10;
      GT_STORE_P(target_ptr->ptr_4 , (void *) object_ptr);
      GT_STORE_P(target_ptr->ptr_8 , (void *) node_ptr);
      GT_STORE_P(target_ptr->ptr_c , (void *) owner_ptr);
      item_ptr = (void *) (&target_ptr->ptr_10);
    }
    while (((void *) slot_ptr) != ((s32 *) (((u8 *) frame.slot_140) + 48)));
    object_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_14);
    target_ptr->s32_18 = entry_ptr->s32_18;
    GT_STORE_P(target_ptr->ptr_10 , (void *) object_ptr);
    GT_STORE_P(target_ptr->ptr_14 , (void *) node_ptr);
    if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr, frame.slot_180[0]) == 0)
    {
      GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr, frame.slot_180[4]));
      item_ptr = (void *) FUN_0015e4ec((LocalView_p2r9g_b03_00_NestedView_000fb228_3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0)) + 0x10));
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      if (object_ptr == 0)
      {
        GT_STORE_P(frame.slot_2cc , 0);
        GT_STORE_P(frame.slot_2c8 , 0);
      }
      else
      {
        FUN_00330888(((void *) object_ptr) + 0x6c);
        node_ptr = (void *) FUN_00328b18(((void *) object_ptr) + 8, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr, frame.slot_180[4]), 0x80);
        FUN_00330b24(((void *) object_ptr) + 0x6c);
        slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_4);
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
        if (slot_ptr != 0)
        {
          GT_STORE_P(slot_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, slot_ptr->ptr_4) + 1));
          item_ptr = (LocalView_p2r9g_b03_00_000fb228_ptr *) (((u8 *) slot_ptr) + 4);
          item_ptr->s32_0 = item_ptr->s32_0 + 1;
          item_ptr->s32_0 = item_ptr->s32_0 + 1;
        }
        GT_STORE_P(frame.slot_2cc , (void *) node_ptr);
        GT_STORE_P(frame.slot_2c8 , (void *) FUN_0035e344(0x18));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8)->ptr_0 , (void *) gen_tbl_004bef90);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[3], (void *) ((void *) node_ptr));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[4], (void *) ((void *) object_ptr));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[5], (void *) ((void *) slot_ptr));
        if (slot_ptr != 0)
        {
          GT_STORE_P(slot_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, slot_ptr->ptr_4) + 1));
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_4);
          GT_STORE_P(slot_ptr->ptr_4 , (void *) (((u8 *) owner_ptr) + (-1)));
          if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr, 0);
            owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_8);
            GT_STORE_P(slot_ptr->ptr_8 , (void *) (((u8 *) owner_ptr) + (-1)));
            if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr, 0);
            }
          }
        }
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8) == 0)
        {
          FUN_003b93b4(object_ptr, node_ptr);
        }
        if ((slot_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_4), GT_STORE_P(slot_ptr->ptr_4 , (LocalView_p2r9g_b03_00_000fb228_tmp *) (((u8 *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr, 0);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_8);
          GT_STORE_P(slot_ptr->ptr_8 , (LocalView_p2r9g_b03_00_000fb228_tmp *) (((u8 *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr, 0);
          }
        }
        FUN_0038a380(&frame.slot_2c8, node_ptr, node_ptr);
        if ((slot_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_4), GT_STORE_P(slot_ptr->ptr_4 , (LocalView_p2r9g_b03_00_000fb228_tmp *) (((u8 *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr, 0);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_8);
          GT_STORE_P(slot_ptr->ptr_8 , (LocalView_p2r9g_b03_00_000fb228_tmp *) (((u8 *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr, 0);
          }
        }
      }
      FUN_0030c170(frame.slot_100, frame.slot_2c4, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_2cc), GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr, frame.slot_40), 1);
      item_ptr = (void *) frame.slot_1c0;
      slot_ptr = (void *) frame.slot_100;
      do
      {
        entry_ptr = (void *) slot_ptr;
        target_ptr = (void *) item_ptr;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, entry_ptr->ptr_4);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_8);
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp4, entry_ptr->ptr_c);
        target_ptr->s32_0 = entry_ptr->s32_0;
        slot_ptr = (void *) (((void *) entry_ptr) + 4);
        GT_STORE_P(target_ptr->ptr_4 , (void *) object_ptr);
        GT_STORE_P(target_ptr->ptr_8 , (void *) node_ptr);
        GT_STORE_P(target_ptr->ptr_c , (void *) owner_ptr);
        item_ptr = (void *) (((void *) target_ptr) + 4);
      }
      while (((void *) slot_ptr) != (frame.slot_100 + 0xc));
      object_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_14);
      target_ptr->s32_18 = entry_ptr->s32_18;
      GT_STORE_P(target_ptr->ptr_10 , (void *) object_ptr);
      GT_STORE_P(target_ptr->ptr_14 , (void *) node_ptr);
      if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_1c0[0]) == 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
        GT_STORE_P(frame.slot_2d0 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8));
        GT_STORE_P(frame.slot_2d4 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_2cc));
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8) != 0)
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1] + 1;
        }
        GT_STORE_P(object_ptr->ptr_28 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_2cc));
        FUN_003aaf98(((void *) object_ptr) + 0x2c, &frame.slot_2d0);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d0);
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d0) == 0)
        {
          label_1:
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);

        }
        else
        {
          object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d0))[1]);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d0))[1], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1)))));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_obj1, ((LocalView_p2r9g_b03_00_000fb228_obj1 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d0))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d0));
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_8);
            GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
              goto label_1;
            }
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
          }
        }
        FUN_0010378c(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, object_ptr->ptr_28));
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
        item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_2c);
        GT_STORE_P(object_ptr->ptr_28 , 0);
        object_ptr->u32_2c = 0;
        if ((item_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_8);
          GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          }
        }
      }
      FUN_003aac80(&frame.slot_2c8);
    }
    FUN_0030ac60(frame.slot_c0, frame.slot_284);
    item_ptr = (void *) frame.slot_1c0;
    slot_ptr = (void *) frame.slot_c0;
    do
    {
      entry_ptr = (void *) slot_ptr;
      target_ptr = (void *) item_ptr;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, entry_ptr->ptr_4);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_8);
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp4, entry_ptr->ptr_c);
      target_ptr->s32_0 = entry_ptr->s32_0;
      slot_ptr = (void *) (((void *) entry_ptr) + 4);
      GT_STORE_P(target_ptr->ptr_4 , (void *) object_ptr);
      GT_STORE_P(target_ptr->ptr_8 , (void *) node_ptr);
      GT_STORE_P(target_ptr->ptr_c , (void *) owner_ptr);
      item_ptr = (void *) (((void *) target_ptr) + 4);
    }
    while (((void *) slot_ptr) != (frame.slot_c0 + 0xc));
    object_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_14);
    target_ptr->s32_18 = entry_ptr->s32_18;
    GT_STORE_P(target_ptr->ptr_10 , (void *) object_ptr);
    GT_STORE_P(target_ptr->ptr_14 , (void *) node_ptr);
    if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_1c0[0]) == 0)
    {
      item_ptr = (void *) FUN_0015e4ec(((LocalView_p2r9g_b03_00_000fb228_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0) + 0x10)));
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      if (object_ptr == 0)
      {
        GT_STORE_P(frame.slot_2cc , 0);
        GT_STORE_P(frame.slot_2c8 , 0);
      }
      else
      {
        FUN_00330888(((void *) object_ptr) + 0x6c);
        node_ptr = (void *) FUN_00328b18(((void *) object_ptr) + 8, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_1c0[4]), 0x80);
        FUN_00330b24(((void *) object_ptr) + 0x6c);
        slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_4);
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
        if (slot_ptr != 0)
        {
          GT_STORE_P(slot_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, slot_ptr->ptr_4) + 1));
          item_ptr = (void *) (((u8 *) slot_ptr) + 4);
          item_ptr->s32_0 = item_ptr->s32_0 + 1;
          item_ptr->s32_0 = item_ptr->s32_0 + 1;
        }
        GT_STORE_P(frame.slot_2cc , (void *) node_ptr);
        GT_STORE_P(frame.slot_2c8 , (void *) FUN_0035e344(0x18));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1], (void *) ((void *) ((LocalView_p2r9g_b03_00_000fb228_tmp *) ((__INTPTR_TYPE__) 1))));
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8)->ptr_0 , (void *) gen_tbl_004bef90);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[2], (void *) ((void *) ((LocalView_p2r9g_b03_00_000fb228_tmp *) ((__INTPTR_TYPE__) 1))));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[3], (void *) ((void *) ((void *) node_ptr)));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[4], (void *) ((void *) ((void *) object_ptr)));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[5], (void *) ((void *) ((LocalView_p2r9g_b03_00_000fb228_tmp *) ((__INTPTR_TYPE__) ((s32) ((__INTPTR_TYPE__) slot_ptr))))));
        if (slot_ptr != 0)
        {
          GT_STORE_P(slot_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, slot_ptr->ptr_4) + 1));
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_4);
          GT_STORE_P(slot_ptr->ptr_4 , (void *) (((void *) owner_ptr) + (-1)));
          if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr, 0);
            owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_8);
            GT_STORE_P(slot_ptr->ptr_8 , (void *) (((void *) owner_ptr) + (-1)));
            if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr, 0);
            }
          }
        }
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8) == 0)
        {
          FUN_003b93b4(object_ptr, node_ptr);
        }
        if ((slot_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_4), GT_STORE_P(slot_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr, node_ptr);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_8);
          GT_STORE_P(slot_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr, node_ptr);
          }
        }
        FUN_0038a380(&frame.slot_2c8, node_ptr, node_ptr);
        if ((slot_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_4), GT_STORE_P(slot_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr, 0);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, slot_ptr->ptr_8);
          GT_STORE_P(slot_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr, 0);
          }
        }
      }
      FUN_0030c170(frame.slot_80, frame.slot_284, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_2cc), GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_1c0[4]), 1);
      item_ptr = (void *) frame.slot_180;
      slot_ptr = (void *) frame.slot_80;
      do
      {
        entry_ptr = (void *) slot_ptr;
        target_ptr = (void *) item_ptr;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, entry_ptr->ptr_4);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_8);
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp4, entry_ptr->ptr_c);
        target_ptr->s32_0 = entry_ptr->s32_0;
        slot_ptr = (void *) (((void *) entry_ptr) + 4);
        GT_STORE_P(target_ptr->ptr_4 , (void *) object_ptr);
        GT_STORE_P(target_ptr->ptr_8 , (void *) node_ptr);
        GT_STORE_P(target_ptr->ptr_c , (void *) owner_ptr);
        item_ptr = (void *) (((void *) target_ptr) + 4);
      }
      while (((void *) slot_ptr) != (frame.slot_80 + 0xc));
      object_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_0);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, entry_ptr->ptr_14);
      target_ptr->s32_18 = entry_ptr->s32_18;
      GT_STORE_P(target_ptr->ptr_10 , (void *) object_ptr);
      GT_STORE_P(target_ptr->ptr_14 , (void *) node_ptr);
      if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr, frame.slot_180[0]) == 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
        GT_STORE_P(frame.slot_2d8 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8));
        GT_STORE_P(frame.slot_2dc , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_2cc));
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8) != 0)
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1] + 1;
        }
        GT_STORE_P(object_ptr->ptr_34 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, frame.slot_2cc));
        FUN_003aaf98(((void *) object_ptr) + 0x38, &frame.slot_2d8);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d8);
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d8) == 0)
        {
          label_2:
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);

        }
        else
        {
          object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d8))[1]);
          GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d8))[1], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1)))));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_obj2, ((LocalView_p2r9g_b03_00_000fb228_obj2 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d8))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2d8));
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_8);
            GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
            if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
              goto label_2;
            }
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
          }
          else
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
          }
        }
        FUN_000f9df8(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr5, object_ptr->ptr_34));
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
        item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_38);
        GT_STORE_P(object_ptr->ptr_34 , 0);
        object_ptr->u32_38 = 0;
        if ((item_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_8);
          GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          }
        }
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8);
      if ((GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8) != 0) && ((object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))[1], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1))))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_obj3, ((LocalView_p2r9g_b03_00_000fb228_obj3 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2c8));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
        }
      }
    }
    object_ptr = (void *) FUN_0035e344(0x3c);
    FUN_00324d34(object_ptr);
    object_ptr->u32_2c = 0;
    object_ptr->u8_30 = 0;
    GT_STORE_P(object_ptr->ptr_34 , 0);
    object_ptr->u32_38 = 0;
    GT_STORE_P(frame.slot_2f8 , (void *) object_ptr);
    FUN_003ce5e4(&frame.slot_2e4, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0), frame.slot_204, frame.slot_244, &frame.slot_2f8);
    fn_str_coursedata_fix6a6c0f_003ccc84(frame.slot_2e4);
    FUN_003aac80(frame.slot_2e0);
    FUN_0033367c(frame.slot_180, 0x40, gen_str_0049d254, frame.slot_2f4);
    frame.slot_2ec = 0;
    GT_STORE_P(frame.slot_2e8 , 0);
    FUN_003cb9e4(((LocalView_p2r9g_b03_00_000fb228_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0) + 0x3c)), ((LocalView_p2r9g_b03_00_000fb228_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0) + 0x10)), frame.slot_180, &frame.slot_2f8, 0x10, &frame.slot_2ec);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2e8);
    if ((GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2e8) != 0) && ((object_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2e8))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2e8))[1], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1))))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_obj4, ((LocalView_p2r9g_b03_00_000fb228_obj4 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2e8))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2e8));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, item_ptr->ptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
      }
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2f8);
    FUN_00330888(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2f8));
    if ((object_ptr->s32_2c != 0) && (object_ptr->s8_30 == '\0'))
    {
      object_ptr->u8_30 = 1;
      FUN_00330b2c(object_ptr);
      object_ptr->u8_30 = 0;
    }
    FUN_00330b24(object_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
    if (object_ptr->s32_3c == 0)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, object_ptr->ptr_20);
    }
    else
    {
      FUN_000fc058(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 0x0)))) + 0x3c))));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, object_ptr->ptr_20);
    }
    if ((node_ptr == 0) || (object->u8_9 == '\0'))
    {
      object->u8_9 = 1;
    }
    else
    {
      FUN_00378830(((void *) object_ptr) + 0x44, frame.slot_204, 0x20);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0);
      if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, object_ptr->ptr_28) != 0)
      {
        node_ptr = 0;
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, object_ptr->ptr_20) != 0)
        {
          node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, object_ptr->ptr_20)->voidptr_48);
        }
        result = FUN_00103694(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, object_ptr->ptr_28), 1);
        object_ptr = 0;
        if (GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0)->ptr_20) != 0)
        {
          object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0)->ptr_20)->voidptr_48);
        }
        owner_ptr = 0;
        result = FUN_003cb6f4(result, object_ptr->u32_64);
        node_ptr->u32_64 = result;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp3, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0)->ptr_20);
        if (object_ptr != 0)
        {
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp4, object_ptr->ptr_48);
        }
        result = FUN_2dd3_00103694(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0)->u32_28, 4);
        object_ptr = 0;
        if ((*((s32 *) (((LocalView_p2r9g_b03_00_000fb228_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0) + 0x20))))) != 0)
        {
          object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) ((*((s32 *) (((LocalView_p2r9g_b03_00_000fb228_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, object->ptr_0) + 0x20))))) + 0x48))));
        }
        result = FUN_003cb6f4(result, object_ptr->u32_68);
        owner_ptr->u32_68 = result;
      }
      object->u8_8 = 1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2f8);
    FUN_00330888(GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_tmp, frame.slot_2f8));
    if (object_ptr->s32_2c == 0)
    {
      FUN_00330b24(object_ptr);
      record_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_38);
      if (record_ptr != 0)
      {
        GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr3, record_ptr->ptr_0)->ptr_0)(record_ptr, GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr5, object_ptr->ptr_34));
        object_ptr->u32_38 = 0;
        GT_STORE_P(object_ptr->ptr_34 , 0);
      }
      thunk_FUN_003306b4(object_ptr);
      FUN_00360654(object_ptr);
      object->u8_a = 0;
      goto label_3;
    }
    record_ptr = 0;
    item_ptr = 0;
    object_ptr->s32_2c = object_ptr->s32_2c + (-1);
    if (object_ptr->s32_2c == 0)
    {
      slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fb228_ptr5, object_ptr->ptr_34);
      if (slot_ptr != 0)
      {
        record_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_38);
        GT_STORE_P(object_ptr->ptr_34 , 0);
        object_ptr->u32_38 = 0;
        item_ptr = (void *) slot_ptr;
      }
      if (object_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(object_ptr);
      }
    }
    FUN_00330b24(object_ptr);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_000fb228_1, GT_LOAD_P(Vtable_000fb228_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
    }
    if (record_ptr != 0)
    {
      GT_LOAD_FN(Vcall_000fb228_2, GT_LOAD_P(Vtable_000fb228_ptr3, record_ptr->ptr_0)->ptr_0)(record_ptr, item_ptr);
      object->u8_a = 0;
      goto label_3;
    }
  }
  object->u8_a = 0;
  label_3:
  object->u8_c = 0;

  return FUN_0033057c(temp_ptr);
}
