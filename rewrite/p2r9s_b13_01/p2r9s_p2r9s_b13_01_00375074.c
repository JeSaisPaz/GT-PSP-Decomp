/* GT PSP EBOOT 0x00375074 - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_00375074(Arg0Object_f7fa43 *object, Arg1Object_7828fb *object2)
{
  u8 word;
  u8 value;
  u16 data_word;
  void *aux_ptr;
  u8 *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  void *cursor;
  void *work_ptr;
  void *state_ptr;
  void *value_ptr;
  void *context_ptr;
  void *scan_ptr;
  LocalView_p2r9s_b13_01_00375074_ptr2 *object_ptr;
  LocalView_p2r9s_b13_01_00375074_ptr3 *item_ptr;
  void *target;
  if (GT_LOAD_P(u8, object2->ptr_8) == 0)
  {
    return 0;
  }
  data_word = (u16) object->u16_c;
  if (((data_word & 8) == 0) || (object->u32_10 == 0))
  {
    context_ptr = (void *) FUN_0037c4b0(object);
    if (context_ptr != 0)
    {
      return 0xffffffff;
    }
    data_word = (u16) object->u16_c;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00375074_ptr2, object2->ptr_0);
  if ((data_word & 2) != 0)
  {
    label_1:
    value_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);

    context_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    if (value_ptr == 0)
      goto label_2;
    target = (void *) GT_LOAD_FN(Vcall_00375074_1, object->ptr_24);
    object_ptr = (void *) (&object_ptr->ptr_8);
    goto label_3;
  }
  if (((data_word ^ 1) & 1) == 0)
  {
    do
    {
      value_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      item_ptr = (void *) object_ptr;
      label_4:
      context_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);

      object_ptr = ((void *) item_ptr) + 8;
    }
    while (value_ptr == 0);
    label_5:
    temp_ptr = (void *) FUN_00375998(context_ptr, 10, value_ptr);

    state_ptr = value_ptr;
    if (temp_ptr != 0)
    {
      state_ptr = (void *) ((__INTPTR_TYPE__) (temp_ptr - ((u8 *) context_ptr)));
    }
    state_ptr = ((u8 *) state_ptr) + 1;
    data_ptr = (void *) GT_LOAD_P(u8, object->ptr_0);
    scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_14);
    value = 1;
    cursor = value_ptr;
    if (state_ptr <= value_ptr)
    {
      cursor = state_ptr;
    }
    work_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, object->ptr_8))) + scan_ptr;
    if (data_ptr <= GT_LOAD_P(void, object->voidptr_10))
      goto label_6;
    label_7:
    word = cursor < scan_ptr;

    if (cursor <= work_ptr)
      goto label_8;
    FUN_00375bac(data_ptr, context_ptr, work_ptr);
    GT_STORE_P(object->ptr_0 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_0)) + (u32) (__UINTPTR_TYPE__) work_ptr))));
    temp_ptr = (void *) FUN_91c7_0037407c(object);
    if (temp_ptr == 0)
    {
      label_9:
      state_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) state_ptr) - ((u8 *) work_ptr)));

      if (state_ptr == 0)
        goto label_10;
      do
      {
        temp_ptr = (void *) GT_LOAD_P(u8, object2->ptr_8);
        while (1)
        {
          context_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) context_ptr) + (u32) (__UINTPTR_TYPE__) work_ptr));
          value_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) value_ptr) - ((u8 *) work_ptr)));
          GT_STORE_P(object2->ptr_8 , (u8 *) ((__INTPTR_TYPE__) (temp_ptr - ((u8 *) work_ptr))));
          if ((temp_ptr - ((u8 *) work_ptr)) == 0)
          {
            return 0;
          }
          if (value_ptr == 0)
          {
            value_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
            item_ptr = (void *) object_ptr;
            goto label_4;
          }
          if (!value)
            goto label_5;
          data_ptr = (void *) GT_LOAD_P(u8, object->ptr_0);
          scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_14);
          cursor = value_ptr;
          if (state_ptr <= value_ptr)
          {
            cursor = state_ptr;
          }
          work_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, object->ptr_8))) + scan_ptr;
          if (GT_LOAD_P(void, object->voidptr_10) < data_ptr)
            goto label_7;
          label_6:
          word = cursor < scan_ptr;

          label_8:
          work_ptr = cursor;

          if (!word)
          {
            work_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00375074_1, object->ptr_24)(object->u32_1c, context_ptr, 0));
            if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
              goto label_9;
            goto label_11;
          }
          FUN_00375bac(data_ptr, context_ptr, work_ptr);
          state_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) state_ptr) - ((u8 *) work_ptr)));
          GT_STORE_P(object->ptr_8 , (u8 *) ((__INTPTR_TYPE__) (((u8 *) ((void *) GT_LOAD_P(u8, object->ptr_8))) - ((u8 *) ((void *) work_ptr)))));
          GT_STORE_P(object->ptr_0 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, object->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) work_ptr)))));
          if (state_ptr != 0)
            break;
          label_10:
          temp_ptr = (void *) FUN_91c7_0037407c(object);

          value = 0;
          if (temp_ptr != 0)
            goto label_11;
          temp_ptr = (void *) GT_LOAD_P(u8, object2->ptr_8);
        }

      }
      while (1);
    }
    data_word = (u16) object->u16_c;
    goto label_12;
  }
  value_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
  while (1)
  {
    context_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    item_ptr = (void *) (&object_ptr->ptr_8);
    if (value_ptr != 0)
      break;
    value_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
    context_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    item_ptr = ((void *) object_ptr) + 0x10;
    if (value_ptr != 0)
      break;
    label_13:
    value_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);

    object_ptr = (void *) item_ptr;
  }

  label_14:
  state_ptr = (void *) GT_LOAD_P(u8, object->ptr_8);

  if ((data_word & 0x200) == 0)
  {
    cursor = (void *) GT_LOAD_P(u8, object->ptr_0);
    if (((void *) GT_LOAD_P(void, object->voidptr_10)) < cursor)
    {
      if (value_ptr <= state_ptr)
      {
        state_ptr = (void *) GT_LOAD_P(void, object->voidptr_14);
        goto label_15;
      }
      FUN_00375bac(cursor, context_ptr, state_ptr);
      GT_STORE_P(object->ptr_0 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, object->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) state_ptr)))));
      temp_ptr = (void *) FUN_91c7_0037407c(object);
      if (temp_ptr != 0)
      {
        object->u16_c = ((u16) object->u16_c) | 0x40;
        return 0xffffffff;
      }
      temp_ptr = (void *) GT_LOAD_P(u8, object2->ptr_8);
      goto label_16;
    }
    state_ptr = (void *) GT_LOAD_P(void, object->voidptr_14);
    label_15:
    if (value_ptr < state_ptr)
    {
      FUN_00375bac(cursor, context_ptr, value_ptr);
      GT_STORE_P(object->ptr_8 , (u8 *) ((__INTPTR_TYPE__) ((s32) ((__INTPTR_TYPE__) (((u8 *) ((void *) GT_LOAD_P(u8, object->ptr_8))) - ((u8 *) ((void *) value_ptr)))))));
      GT_STORE_P(object->ptr_0 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, object->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) value_ptr)))));
      state_ptr = value_ptr;
      goto label_17;
    }

    state_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00375074_1, object->ptr_24)(object->u32_1c, context_ptr, 0));
    if (((s32) ((__INTPTR_TYPE__) state_ptr)) < 1)
      goto label_11;
  }
  else
  {
    if ((state_ptr < value_ptr) && ((data_word & 0x80) != 0))
    {
      data_ptr = (void *) GT_LOAD_P(u8, object->ptr_0);
      state_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
      call_ptr = (void *) FUN_003756c4();
      scan_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) value_ptr)) + (((u8 *) data_ptr) - ((u8 *) state_ptr))));
      cursor = (void *) FUN_00331eb8(call_ptr, object->u32_10, scan_ptr);
      if (cursor == 0)
        goto label_11;
      GT_STORE_P(object->ptr_0 , (void *) (cursor + (((u8 *) data_ptr) - ((u8 *) state_ptr))));
      GT_STORE_P(object->ptr_14 , (void *) scan_ptr);
      GT_STORE_P(object->ptr_10 , (void *) ((void *) cursor));
      GT_STORE_P(object->ptr_8 , (void *) value_ptr);
      state_ptr = value_ptr;
    }
    if (value_ptr < state_ptr)
    {
      state_ptr = value_ptr;
    }
    FUN_e4c3_00375bac(GT_LOAD_P(u8, object->ptr_0), context_ptr, state_ptr);
    GT_STORE_P(object->ptr_8 , (u8 *) ((__INTPTR_TYPE__) (((u8 *) GT_LOAD_P(u8, object->ptr_8)) - ((u8 *) state_ptr))));
    GT_STORE_P(object->ptr_0 , (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, object->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) state_ptr)))));
    state_ptr = value_ptr;
  }
  label_17:
  temp_ptr = (void *) GT_LOAD_P(u8, object2->ptr_8);

  label_16:
  value_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) value_ptr) - ((u8 *) state_ptr)));

  context_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) context_ptr)) + ((u32) ((__UINTPTR_TYPE__) state_ptr))));
  GT_STORE_P(object2->ptr_8 , (u8 *) ((__INTPTR_TYPE__) (((u8 *) temp_ptr) - ((u8 *) state_ptr))));
  if ((((u8 *) temp_ptr) - ((u8 *) state_ptr)) == 0)
  {
    return 0;
  }
  data_word = (u16) object->u16_c;
  if (value_ptr == 0)
    goto label_13;
  goto label_14;
  label_2:
  value_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);

  context_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00375074_ptr3, object_ptr->ptr_8);
  object_ptr = ((void *) object_ptr) + 0x10;
  if (value_ptr != 0)
  {
    target = (void *) GT_LOAD_FN(Vcall_00375074_1, object->ptr_24);
    label_3:
    while (1)
    {
      state_ptr = (void *) ((__INTPTR_TYPE__) 0x400);
      if (((u32) ((__UINTPTR_TYPE__) value_ptr)) < 0x401)
      {
        state_ptr = value_ptr;
      }
      temp_ptr = (void *) ((__INTPTR_TYPE__) ((u32 (*)(u32, void *, void *)) target)(object->u32_1c, context_ptr, state_ptr));
      if (((s32) (((u32) ((__UINTPTR_TYPE__) temp_ptr)))) < 1)
        goto label_11;
      aux_ptr = (void *) GT_LOAD_P(u8, object2->ptr_8);
      value_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) value_ptr) - ((u8 *) temp_ptr)));
      context_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) context_ptr)) + ((u32) ((__UINTPTR_TYPE__) temp_ptr))));
      GT_STORE_P(object2->ptr_8 , (u8 *) ((__INTPTR_TYPE__) (((u8 *) aux_ptr) - ((u8 *) temp_ptr))));
      if ((((u8 *) aux_ptr) - ((u8 *) temp_ptr)) == 0)
      {
        return 0;
      }
      if (value_ptr == 0)
        break;
      target = (void *) GT_LOAD_FN(Vcall_00375074_1, object->ptr_24);
    }


  }
  goto label_1;
  label_11:
  data_word = (u16) object->u16_c;

  label_12:
  object->u16_3 = data_word | 0x40;

  return 0xffffffff;
}
