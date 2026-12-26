/* GT PSP EBOOT 0x003bc9ec - leaf helper */
#include "p2r9g_b14_01.h"
void fn_str_vector_m_insert_aux_003bc9ec(Arg0Object_4dcdf3 *object, Arg1Object_7cdaae *object2, Arg2Object_2d4a3d *object3)
{
  Frame_003bc9ec frame;
  LocalView_p2r9g_b14_01_003bc9ec_ptr *object_ptr;
  LocalView_p2r9g_b14_01_003bc9ec_tmp *item_ptr;
  u32 state;
  u32 word;
  s32 offset;
  u32 status;
  u32 value;
  LocalView_p2r9g_b14_01_003bc9ec_ptr2 *node_ptr;
  LocalView_p2r9g_b14_01_003bc9ec_ptr3 *record_ptr;
  LocalView_p2r9g_b14_01_003bc9ec_ptr4 *owner_ptr;
  LocalView_p2r9g_b14_01_003bc9ec_tmp *target_ptr;
  LocalView_p2r9g_b14_01_003bc9ec_ptr5 *slot_ptr;
  void *cursor;
  void *aux_ptr;
  u8 *object2_bytes = (u8 *) object2;
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (((void *) object_ptr) != GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, object->ptr_8))
  {
    if (object_ptr == 0)
    {
      item_ptr = 0;
    }
    else
    {
      item_ptr = (LocalView_p2r9g_b14_01_003bc9ec_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[-1]);
      object_ptr->u32_0 = ((u32 *) object_ptr)[-2];
      GT_STORE_P(object_ptr->ptr_4 , (void *) item_ptr);
      if (item_ptr != 0)
      {
        item_ptr->s32_4 = item_ptr->s32_4 + 1;
      }
      item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    }
    item_ptr = ((void *) item_ptr) + 8;
    GT_STORE_P(object->ptr_4 , (void *) ((void *) item_ptr));
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, object3->ptr_4);
    frame.slot_40 = object3->u32_0;
    if (slot_ptr != 0)
    {
      GT_STORE_P(slot_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, slot_ptr->ptr_4) + 1));
      item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    }
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) (((void *) item_ptr) + (-16))) - object2_bytes) >> 3));
    if (cursor != 0)
    {
      target_ptr = 0;
      owner_ptr = ((void *) item_ptr) + (-24);
      object_ptr = ((void *) item_ptr) + (-8);
      do
      {
        ((u32 *) object_ptr)[-2] = owner_ptr->u32_0;
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, owner_ptr->ptr_4);
        record_ptr = ((void *) object_ptr) + (-4);
        if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != ((u32 *) object_ptr)[-1])
        {
          if (item_ptr == 0)
          {
            node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          }
          else
          {
            item_ptr->s32_4 = item_ptr->s32_4 + 1;
            node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          }
          if (node_ptr == 0)
          {
            label_1:
            GT_STORE_P(record_ptr->ptr_0 , (Vtable_003bc9ec_ptr3 *) item_ptr);

          }
          else
          {
            offset = node_ptr->s32_4;
            node_ptr->s32_4 = offset + (-1);
            if (offset == 1)
            {
              GT_LOAD_FN(Vcall_003bc9ec_1, GT_LOAD_P(Vtable_003bc9ec_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
              offset = node_ptr->s32_8;
              node_ptr->s32_8 = offset + (-1);
              if (offset == 1)
              {
                GT_LOAD_FN(Vcall_003bc9ec_1, GT_LOAD_P(Vtable_003bc9ec_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
                goto label_1;
              }
              GT_STORE_P(record_ptr->ptr_0 , (Vtable_003bc9ec_ptr3 *) item_ptr);
            }
            else
            {
              GT_STORE_P(record_ptr->ptr_0 , (Vtable_003bc9ec_ptr3 *) item_ptr);
            }
          }
        }
        target_ptr = ((void *) target_ptr) + 1;
        if (cursor == target_ptr)
          break;
        owner_ptr = (LocalView_p2r9g_b14_01_003bc9ec_ptr4 *) (((u8 *) owner_ptr) + (-8));
        object_ptr = (LocalView_p2r9g_b14_01_003bc9ec_ptr *) (((u8 *) object_ptr) + (-8));
      }
      while (1);
    }
    object_ptr = (LocalView_p2r9g_b14_01_003bc9ec_ptr *) (object2_bytes + 4);
    object2->u32_0 = frame.slot_40;
    if (slot_ptr == GT_LOAD_P(void, object2->voidptr_4))
      goto label_2;
    if (slot_ptr == 0)
    {
      record_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }
    else
    {
      GT_STORE_P(slot_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, slot_ptr->ptr_4) + 1));
      record_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }
    if (record_ptr != 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b14_01_003bc9ec_tmp *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) slot_ptr));
        goto label_2;
      }
      GT_LOAD_FN(Vcall_003bc9ec_1, GT_LOAD_P(Vtable_003bc9ec_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b14_01_003bc9ec_tmp *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) slot_ptr));
        goto label_2;
      }
      GT_LOAD_FN(Vcall_003bc9ec_1, GT_LOAD_P(Vtable_003bc9ec_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
    }
    GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) slot_ptr));
    label_2:
    if (slot_ptr == 0)
    {
      return;
    }

    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, slot_ptr->ptr_4);
    GT_STORE_P(slot_ptr->ptr_4 , (LocalView_p2r9g_b14_01_003bc9ec_tmp *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      return;
    }
    GT_LOAD_FN(Vcall_003bc9ec_1, GT_LOAD_P(Vtable_003bc9ec_ptr5, slot_ptr->ptr_0)->ptr_8)(slot_ptr);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, slot_ptr->ptr_8);
    GT_STORE_P(slot_ptr->ptr_8 , (LocalView_p2r9g_b14_01_003bc9ec_tmp *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003bc9ec_1, GT_LOAD_P(Vtable_003bc9ec_ptr5, slot_ptr->ptr_0)->ptr_c)(slot_ptr);
      return;
    }
    return;
  }
  value = 0x1fffffff;
  state = (((s32) ((__INTPTR_TYPE__) object_ptr)) - object->s32_0) >> 3;
  if (state == 0x1fffffff)
  {
    FUN_00356ddc(gen_str_0049cddc);
    state = 0x1fffffff;
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    item_ptr = 0;
    if (status < state)
    {
      status = value;
    }
    else
    {
      cursor = 0;
      if (status == 0)
        goto label_3;
    }
  }
  cursor = (void *) ((__INTPTR_TYPE__) (status << 3));
  aux_ptr = (void *) FUN_91c7_00331da0(cursor);
  label_3:
  object_ptr = (void *) FUN_003bc99c((void *) ((__INTPTR_TYPE__) object->s32_0), (u32 *) object2, aux_ptr);

  if (object_ptr != 0)
  {
    object_ptr->u32_0 = object3->u32_0;
    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003bc9ec_tmp, object3->ptr_4);
    GT_STORE_P(object_ptr->ptr_4 , (void *) target_ptr);
    if (target_ptr != 0)
    {
      target_ptr->s32_4 = target_ptr->s32_4 + 1;
    }
  }
  target_ptr = (void *) FUN_ea6b_fixfc713a_003bc99c(object2, GT_LOAD_P(void, object->voidptr_4), (LocalView_p2r9g_b14_01_003bc9ec_ptr *) (((u8 *) object_ptr) + 8), frame.slot_4f);
  FUN_003bc8e4(object->s32_0, object->s32_4, &frame.slot_50);
  if (object->s32_0 != 0)
  {
    FUN_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) aux_ptr)) + cursor));
  GT_STORE_P(object->ptr_4 , (void *) ((void *) target_ptr));
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  return;
}
