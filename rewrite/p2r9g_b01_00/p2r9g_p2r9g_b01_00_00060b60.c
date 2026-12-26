/* GT PSP EBOOT 0x00060b60 - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_00060b60(Arg0Object_6dc041 *value, void *value2, u32 value3, u32 value4)
{
  Frame_00060b60 frame;
  u64 word;
  u64 data_word;
  void *cursor;
  void *scan_ptr;
  LocalView_p2r9g_b01_00_00060b60_ptr *object_ptr;
  LocalView_p2r9g_b01_00_00060b60_ptr2 *item_ptr;
  LocalView_p2r9g_b01_00_00060b60_ptr3 *node_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b01_00_00060b60_ptr4 *record_ptr;
  u64 result;
  u64 call_result;
  u64 state;
  LocalView_p2r9g_b01_00_00060b60_obj3 *walk_ptr;
  aux_ptr = &value->u32_44cc;
  cursor = (void *) FUN_0015e4fc(aux_ptr);
  if (cursor != 0)
  {
    return;
  }
  record_ptr = (void *) (&value->s32_44d0);
  frame.slot_b4 = value3;
  frame.slot_b0 = value4;
  FUN_0015f418(&frame.slot_6c, &frame.slot_b4);
  value->u32_44cc = frame.slot_6c;
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_68)) != GT_LOAD_P(void, value->voidptr_44d0))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_68) != 0)
    {
      GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_68)->s32_4 = GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_68)->s32_4 + 1;
    }
    object_ptr = (void *) GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_1:
      GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_00060b60_ptr4 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_68)));

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_1;
        }
        GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_00060b60_ptr4 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_68)));
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_00060b60_ptr4 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_68)));
      }
    }
  }
  value->u32_44d4 = frame.slot_64;
  record_ptr = (void *) (&value->s32_44d8);
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_60)) != GT_LOAD_P(void, value->voidptr_44d8))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_60) != 0)
    {
      GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_60)->s32_4 = GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_60)->s32_4 + 1;
    }
    object_ptr = (void *) GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_2:
      GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_00060b60_ptr4 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_60)));

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_2;
        }
        GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_00060b60_ptr4 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_60)));
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_0 , (void *) ((Vtable_00060b60_ptr4 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_1, frame.slot_60)));
      }
    }
  }
  FUN_0038ad98(&frame.slot_6c);
  frame.slot_a8 = 0x113000;
  frame.slot_a0 = 0x142800;
  frame.slot_5c = 0;
  GT_STORE_P(frame.slot_58 , 0);
  frame.slot_54 = 0;
  GT_STORE_P(frame.slot_50 , 0);
  frame.slot_4c = 0;
  GT_STORE_P(frame.slot_48 , 0);
  frame.slot_44 = 0;
  GT_STORE_P(frame.slot_40 , 0);
  frame.slot_3c = 0;
  GT_STORE_P(frame.slot_38 , 0);
  GT_STORE_P(frame.slot_34 , 0);
  result = FUN_0015e6c8(aux_ptr);
  word = result;
  if (((u32) result) < 0x69000)
  {
    label_3:
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58);

    GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) word) >> 0x20)));
    GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) word));
    GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));
    GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) result));
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_44d0);
    frame.slot_5c = value->u32_44cc;
    if (((void *) object_ptr) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))
    {
      if (object_ptr != 0)
      {
        GT_STORE_P(object_ptr->ptr_4 , (void *) (GT_LOAD_P(void, object_ptr->voidptr_4) + 1));
      }
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58) == 0)
      {
        label_4:
        GT_STORE_P(frame.slot_58 , (void *) object_ptr);

      }
      else
      {
        cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1], (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj1, ((LocalView_p2r9g_b01_00_00060b60_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58));
          word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) frame.slot_bc);
          result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) frame.slot_30);
          cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
            word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) frame.slot_bc);
            result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) frame.slot_30);
            goto label_4;
          }
          GT_STORE_P(frame.slot_58 , (void *) object_ptr);
        }
        else
        {
          GT_STORE_P(frame.slot_58 , (void *) object_ptr);
        }
      }
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
    GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) word) >> 0x20)));
    GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) word));
    GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));
    GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) result));
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_44d8);
    frame.slot_54 = value->u32_44d4;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
    frame.slot_dc = (((u64) ((u32) GenLoadLE(&frame.slot_dc, 4, 4))) << 32) | ((u32) frame.slot_dc);
    frame.slot_cc = (((u64) ((u32) GenLoadLE(&frame.slot_cc, 4, 4))) << 32) | ((u32) frame.slot_cc);
    frame.slot_d4 = (((u64) ((u32) GenLoadLE(&frame.slot_d4, 4, 4))) << 32) | ((u32) frame.slot_d4);
    if (((void *) item_ptr) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))
    {
      if (item_ptr != 0)
      {
        GT_STORE_P(item_ptr->ptr_4 , (void *) (GT_LOAD_P(void, item_ptr->voidptr_4) + 1));
      }
      object_ptr = (void *) item_ptr;
      frame.slot_dc = (((u64) ((u32) GenLoadLE(&frame.slot_dc, 4, 4))) << 32) | ((u32) frame.slot_dc);
      frame.slot_cc = (((u64) ((u32) GenLoadLE(&frame.slot_cc, 4, 4))) << 32) | ((u32) frame.slot_cc);
      frame.slot_d4 = (((u64) ((u32) GenLoadLE(&frame.slot_d4, 4, 4))) << 32) | ((u32) frame.slot_d4);
      if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1], (void *) (cursor + (-1))), frame.slot_dc = (((u64) ((u32) GenLoadLE(&frame.slot_dc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_dc)), frame.slot_cc = (((u64) ((u32) GenLoadLE(&frame.slot_cc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_cc)), frame.slot_d4 = (((u64) ((u32) GenLoadLE(&frame.slot_d4, 4, 4))) << 32) | ((u32) ((u32) frame.slot_d4)), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj2, ((LocalView_p2r9g_b01_00_00060b60_obj2 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50));
        word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
        result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
        cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
        frame.slot_dc = (((u64) ((u32) GenLoadLE(&frame.slot_dc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_dc));
        frame.slot_cc = (((u64) ((u32) GenLoadLE(&frame.slot_cc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_cc));
        frame.slot_d4 = (((u64) ((u32) GenLoadLE(&frame.slot_d4, 4, 4))) << 32) | ((u32) ((u32) frame.slot_d4));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
          word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
          result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
          frame.slot_dc = (((u64) ((u32) GenLoadLE(&frame.slot_dc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_dc));
          frame.slot_cc = (((u64) ((u32) GenLoadLE(&frame.slot_cc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_cc));
          frame.slot_d4 = (((u64) ((u32) GenLoadLE(&frame.slot_d4, 4, 4))) << 32) | ((u32) ((u32) frame.slot_d4));
        }
      }
    }
  }
  else
  {
    frame.slot_30 = result;
    frame.slot_bc = result;
    frame.slot_c4 = FUN_0015e6c8(aux_ptr);
    word = (((u64) ((s32) (frame.slot_c4 >> 0x20))) << 32) | ((u32) ((u32) frame.slot_bc));
    result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((s32) frame.slot_c4));
    if (frame.slot_c4 < 0x11300000000000)
      goto label_3;
    frame.slot_ac = 0x69000;
    frame.slot_30 = frame.slot_c4;
    FUN_0015eac0(&frame.slot_7c, aux_ptr, &frame.slot_ac);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78);
    frame.slot_5c = frame.slot_7c;
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78)) == GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))
    {
    }
    else
    {
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78))[1] + 1;
      }
      if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj1, ((LocalView_p2r9g_b01_00_00060b60_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58));
        cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
        }
      }
      GT_STORE_P(frame.slot_58 , (void *) object_ptr);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_70);
    frame.slot_54 = frame.slot_74;
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_70) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_70) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_70))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_70))[1] + 1;
      }
      if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj2, ((LocalView_p2r9g_b01_00_00060b60_obj2 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      GT_STORE_P(frame.slot_50 , (void *) record_ptr);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_70);
    }
    if (record_ptr == 0)
    {
      label_5:
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78);

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_8)(record_ptr);
        cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78);
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
          goto label_5;
        }
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr, frame.slot_78);
      }
    }
    if ((object_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      }
    }
    or_reserve_5_0038c4d8(&frame.slot_3c, value2);
    if (value2 != 0)
    {
      cursor = 0;
      do
      {
        call_result = FUN_0015e6c8(aux_ptr);
        word = (((u64) ((s32) (((u64) call_result) >> 0x20))) << 32) | ((u32) ((u32) frame.slot_bc));
        result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) call_result));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
        frame.slot_dc = (((u64) ((u32) GenLoadLE(&frame.slot_dc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_dc));
        frame.slot_cc = call_result;
        if (((u32) call_result) < 0x2bc00)
          goto label_6;
        frame.slot_30 = call_result;
        state = FUN_0015e6c8(aux_ptr);
        word = (((u64) ((s32) (state >> 0x20))) << 32) | ((u32) ((u32) frame.slot_bc));
        result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((s32) state));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
        frame.slot_dc = (((u64) ((u32) GenLoadLE(&frame.slot_dc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_dc));
        frame.slot_d4 = state;
        if (state < 0x14280000000000)
          goto label_6;
        frame.slot_a4 = 0x2bc00;
        frame.slot_30 = state;
        FUN_0015eac0(&frame.slot_8c, aux_ptr, &frame.slot_a4);
        if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38)) == GT_LOAD_P(u32, frame.slot_34))
        {
          fn_str_vector_m_insert_aux_0038b81c(&frame.slot_3c, GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38), &frame.slot_8c);
        }
        else
        {
          if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38) != 0)
          {
            GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38)->u32_0 = frame.slot_8c;
            GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38)->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88));
            if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88) != 0)
            {
              ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88))[1] + 1;
            }
            GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38)->ptr_8 , (void *) GT_LOAD_P(void, frame.slot_84));
            GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38)->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80));
            if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80) != 0)
            {
              ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80))[1] + 1;
            }
          }
          GT_STORE_P(frame.slot_38 , (LocalView_p2r9g_b01_00_NestedView_00060b60_3 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38))) + 16)));
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80);
        if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80) != 0) && ((walk_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80))[1], (void *) ((void *) ((void *) (((void *) walk_ptr) + (-1))))), walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj3, ((LocalView_p2r9g_b01_00_00060b60_obj3 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_80));
          scan_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
          }
        }
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88);
        if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88) != 0) && ((walk_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88))[1], (void *) ((void *) ((void *) (((void *) walk_ptr) + (-1))))), walk_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj4, ((LocalView_p2r9g_b01_00_00060b60_obj4 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_obj3, frame.slot_88));
          scan_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
          if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
          }
        }
        cursor = cursor + 1;
      }
      while (value2 != cursor);
    }
    frame.slot_dc = FUN_0015e6c8(aux_ptr);
    frame.slot_30 = frame.slot_dc;
    FUN_0015eac0(&frame.slot_9c, aux_ptr, &frame.slot_dc);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98);
    frame.slot_4c = frame.slot_9c;
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98)) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98))[1] + 1;
      }
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48) == 0)
      {
        label_7:
        GT_STORE_P(frame.slot_48 , (void *) record_ptr);

      }
      else
      {
        cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))[1]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj5, ((LocalView_p2r9g_b01_00_00060b60_obj5 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48));
          cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
          GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            goto label_7;
          }
          GT_STORE_P(frame.slot_48 , (void *) record_ptr);
        }
        else
        {
          GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98));
        }
      }
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_90);
    frame.slot_44 = frame.slot_94;
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_90) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_90) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_90))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_90))[1] + 1;
      }
      if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj6, ((LocalView_p2r9g_b01_00_00060b60_obj6 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      GT_STORE_P(frame.slot_40 , (void *) record_ptr);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_90);
    }
    if (record_ptr == 0)
    {
      label_8:
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98);

      call_result = frame.slot_30;
      data_word = frame.slot_bc;
    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_8)(record_ptr);
        cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98);
        call_result = frame.slot_30;
        data_word = frame.slot_bc;
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
          goto label_8;
        }
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr2, frame.slot_98);
        call_result = frame.slot_30;
        data_word = frame.slot_bc;
      }
    }
    GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) data_word) >> 0x20)));
    GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) data_word));
    GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) call_result) >> 0x20)));
    GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) call_result));
    word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
    result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
    if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30)), word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc)), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      frame.slot_30 = call_result;
      frame.slot_bc = data_word;
      GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
      word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
      result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
        result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
      }
    }
  }
  label_6:
  GT_STORE_P(frame.slot_50 , (void *) object_ptr);

  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58);
  GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) word) >> 0x20)));
  GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) word));
  GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));
  GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) result));
  value->u32_44dc = frame.slot_5c;
  node_ptr = (void *) (&value->ptr_44e0);
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58)) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr3, value->ptr_44e0))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1] + 1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, node_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_9:
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
        result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
          result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
          goto label_9;
        }
        GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58));
      }
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
  GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) word) >> 0x20)));
  GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) word));
  GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));
  GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) result));
  value->u32_44e4 = frame.slot_54;
  node_ptr = (void *) (&value->ptr_44e8);
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50)) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr3, value->ptr_44e8))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1] + 1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, node_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_10:
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
        result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
          result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
          goto label_10;
        }
        GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50));
      }
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48);
  GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) word) >> 0x20)));
  GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) word));
  GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));
  GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) result));
  value->u32_44ec = frame.slot_4c;
  node_ptr = (void *) (&value->ptr_44f0);
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48)) != GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr3, value->ptr_44f0))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))[1] + 1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, node_ptr->ptr_0);
    if (object_ptr == 0)
    {
      label_11:
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
        result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
          result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
          goto label_11;
        }
        GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48));
      }
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40);
  GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) word) >> 0x20)));
  GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) word));
  GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));
  GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) result));
  node_ptr = (void *) ((Arg0Object_6dc041 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) value)) + 0x44f8)));
  value->u32_44f4 = frame.slot_44;
  if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40) == GT_LOAD_P(void, value->voidptr_44f8))
    goto label_12;
  if (GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))[1] + 1;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, node_ptr->ptr_0);
  if (object_ptr != 0)
  {
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
    GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1)));
    if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40));
      goto label_12;
    }
    GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
    result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      goto label_12;
    }
    GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    word = (((u64) ((u32) GenLoadLE(&frame.slot_30, 4, 4))) << 32) | ((u32) ((u32) frame.slot_bc));
    result = (((u64) ((u32) GenLoadLE(&frame.slot_bc, 4, 4))) << 32) | ((u32) ((u32) frame.slot_30));
  }
  GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
  label_12:
  GenStoreLE(&frame.slot_30, 4, 4, (u64) ((u32) (((u64) word) >> 0x20)));

  GenStoreLE(&frame.slot_bc, 0, 4, (u64) ((u32) word));
  GenStoreLE(&frame.slot_bc, 4, 4, (u64) ((u32) (((u64) result) >> 0x20)));
  GenStoreLE(&frame.slot_30, 0, 4, (u64) ((u32) result));
  FUN_0038c024(((Arg0Object_6dc041 *) ((void *) value + 0x44fc)), &frame.slot_3c);
  FUN_0038be44(frame.slot_3c, GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00060b60_3, frame.slot_38), frame.slot_e0);
  if (frame.slot_3c != 0)
  {
    FUN_00331254(frame.slot_3c);
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40);
  if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj6, ((LocalView_p2r9g_b01_00_00060b60_obj6 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_40));
    cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
    GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48);
  if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj5, ((LocalView_p2r9g_b01_00_00060b60_obj5 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_48));
    cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
    GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50);
  if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj2, ((LocalView_p2r9g_b01_00_00060b60_obj2 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_50));
    cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
    GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58);
  if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_obj1, ((LocalView_p2r9g_b01_00_00060b60_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00060b60_ptr4, frame.slot_58));
    cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
    GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00060b60_1, GT_LOAD_P(Vtable_00060b60_ptr4, record_ptr->ptr_0)->ptr_c)(record_ptr);
    }
  }
  return;
}
