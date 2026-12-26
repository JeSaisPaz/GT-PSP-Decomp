/* GT PSP EBOOT 0x00373d5c - leaf helper */
#include "p2r9g_b13_01.h"
void *p2r9g_p2r9g_b13_01_00373d5c(Arg0Object_e38eb1 *value)
{
  u16 state;
  LocalView_p2r9g_b13_01_00373d5c_tmp *object_ptr;
  void *aux_ptr;
  FnPtr_00373d5c_ptr status;
  void *temp_ptr;
  void *call_ptr;
  Vtable_00373d5c_ptr2 *item_ptr;
  void *data_ptr;
  s32 *work_ptr;
  void *cursor;
  LocalView_p2r9g_b13_01_00373d5c_ptr4 *node_ptr;
  void *state_ptr;
  object_ptr = (void *) fn_str_getmodreent_00375e68();
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00373d5c_ptr4, object_ptr->ptr_148);
  if (node_ptr != 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00373d5c_tmp, node_ptr->ptr_4);
    do
    {
      if ((-1) < ((s32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - 1)))
      {
        item_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) node_ptr)) + ((u32) ((__UINTPTR_TYPE__) object_ptr)))) + 4));
        work_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) node_ptr)) + ((u32) ((__UINTPTR_TYPE__) object_ptr)))) + 132));
        state_ptr = (void *) ((__INTPTR_TYPE__) (1 << (((u32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - 1)) & 0x1f)));
        cursor = 0;
        do
        {
          while (1)
          {
            aux_ptr = (void *) ((__INTPTR_TYPE__) (node_ptr->s32_108 & ((u32) ((__UINTPTR_TYPE__) state_ptr))));
            state_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) state_ptr)) >> 1));
            if (aux_ptr != 0)
              break;
            cursor = cursor + 1;
            GT_LOAD_FN(Vcall_00373d5c_1, item_ptr->ptr_0)(value, *work_ptr);
            item_ptr = (Vtable_00373d5c_ptr2 *) (((u8 *) item_ptr) + (-4));
            work_ptr = (s32 *) (((u8 *) work_ptr) + (-4));
            if (cursor == object_ptr)
              goto label_1;
          }

          cursor = cursor + 1;
          GT_LOAD_FN(Vcall_00373d5c_1, item_ptr->ptr_0)(value, *work_ptr);
          item_ptr = (Vtable_00373d5c_ptr2 *) (((u8 *) item_ptr) + (-4));
          work_ptr = (s32 *) (((u8 *) work_ptr) + (-4));
        }
        while (cursor != object_ptr);
      }
      label_1:
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00373d5c_ptr4, node_ptr->ptr_0);

      if (node_ptr == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00373d5c_tmp, node_ptr->ptr_4);
    }
    while (1);
  }
  FUN_00373654(value);
  if (value == 0)
  {
    return 0;
  }
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    data_ptr = (void *) FUN_003756c4();
    FUN_00374430(data_ptr);
    state = value->u16_c;
  }
  else
  {
    state = value->u16_c;
  }
  if (state == 0)
  {
    return 0;
  }
  data_ptr = 0;
  if ((state & 8) == 0)
  {
    status = (FnPtr_00373d5c_ptr) ((__INTPTR_TYPE__) value->u32_2c);
    if (status == 0)
    {
      state = value->u16_c;
    }
    else
    {
      label_2:
      object_ptr = (void *) ((__INTPTR_TYPE__) (*status)(value->u32_1c));

      if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
      {
        data_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
      }
      state = value->u16_c;
    }
  }
  else
  {
    data_ptr = (void *) FUN_0037407c(value);
    status = (FnPtr_00373d5c_ptr) ((__INTPTR_TYPE__) value->u32_2c);
    if (status != 0)
      goto label_2;
    state = value->u16_c;
  }
  if ((state & 0x80) == 0)
  {
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_30);
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
      goto label_3;
    }
  }
  else
  {
    temp_ptr = (void *) FUN_003756c4();
    FUN_003314a4(temp_ptr, value->u32_10);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_30);
    value->u32_10 = 0;
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
      goto label_3;
    }
  }
  if (object_ptr == (((void *) value) + 0x100))
  {
    value->u32_30 = 0;
  }
  else
  {
    temp_ptr = (void *) FUN_003756c4();
    FUN_003314a4(temp_ptr, value->u32_30);
    value->u32_30 = 0;
  }
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
  label_3:
  if (object_ptr == 0)
  {
    value->u16_c = 0;
  }
  else
  {
    temp_ptr = (void *) FUN_003756c4();
    FUN_003314a4(temp_ptr, value->u32_44);
    value->u32_44 = 0;
    value->u16_c = 0;
  }

  return data_ptr;
}
