/* GT PSP EBOOT 0x0038b81c - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_insert_aux_0038b81c(Arg0Object_96ae8b *object, Arg1Object_af0a58 *object2, Arg2Object_af0a58 *object3)
{
  Frame_0038b81c frame;
  Arg2Object_af0a58 *object_ptr;
  u32 state;
  u32 word;
  LocalView_p2r9g_b14_00_0038b81c_tmp3 *item_ptr;
  LocalView_p2r9g_b14_00_0038b81c_tmp3 *node_ptr;
  u32 status;
  u32 value;
  LocalView_p2r9g_b14_00_0038b81c_ptr2 *record_ptr;
  LocalView_p2r9g_b14_00_0038b81c_ptr3 *owner_ptr;
  LocalView_p2r9g_b14_00_0038b81c_ptr4 *target_ptr;
  void *cursor;
  void *aux_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object->ptr_4);
  if (((void *) object_ptr) != GT_LOAD_P(u8, object->ptr_8))
  {
    item_ptr = 0;
    if (object_ptr != 0)
    {
      item_ptr = (LocalView_p2r9g_b14_00_0038b81c_tmp3 *) GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[-3]);
      object_ptr->u32_0 = ((u32 *) object_ptr)[-4];
      GT_STORE_P(object_ptr->ptr_4 , (void *) item_ptr);
      if (item_ptr != 0)
      {
        item_ptr->s32_4 = item_ptr->s32_4 + 1;
      }
      object_ptr->u32_8 = ((u32 *) object_ptr)[-2];
      item_ptr = (LocalView_p2r9g_b14_00_0038b81c_tmp3 *) GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[-1]);
      GT_STORE_P(object_ptr->ptr_c , (void *) item_ptr);
      if (item_ptr != 0)
      {
        item_ptr->s32_4 = item_ptr->s32_4 + 1;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object->ptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) (((void *) item_ptr) + 0x10));
    GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object3->ptr_4));
    frame.slot_50 = object3->u32_0;
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[1] + 1;
    }
    GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object3->ptr_c));
    frame.slot_48 = object3->u32_8;
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[1] + 1;
    }
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object->ptr_4);
    GT_STORE_P(frame.slot_40 , (void *) ((__INTPTR_TYPE__) ((((u8 *) (((void *) item_ptr) + (-32))) - ((u8 *) object2)) >> 4)));
    if (GT_LOAD_P(void, frame.slot_40) != 0)
    {
      cursor = 0;
      target_ptr = ((void *) item_ptr) + (-48);
      object_ptr = ((void *) item_ptr) + (-16);
      do
      {
        ((u32 *) object_ptr)[-4] = target_ptr->u32_0;
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, target_ptr->ptr_4);
        owner_ptr = ((void *) object_ptr) + (-12);
        if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != ((u32 *) object_ptr)[-3])
        {
          if (item_ptr != 0)
          {
            item_ptr->s32_4 = item_ptr->s32_4 + 1;
          }
          record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
          if (record_ptr == 0)
          {
            label_1:
            GT_STORE_P(owner_ptr->ptr_0 , (Vtable_0038b81c_ptr3 *) item_ptr);

          }
          else
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1)));
            if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr);
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b14_00_0038b81c_tmp3 *) (((u8 *) node_ptr) + (-1)));
              if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr);
                goto label_1;
              }
              GT_STORE_P(owner_ptr->ptr_0 , (Vtable_0038b81c_ptr3 *) item_ptr);
            }
            else
            {
              GT_STORE_P(owner_ptr->ptr_0 , (Vtable_0038b81c_ptr3 *) item_ptr);
            }
          }
        }
        ((u32 *) object_ptr)[-2] = target_ptr->u32_8;
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, target_ptr->ptr_c);
        owner_ptr = (LocalView_p2r9g_b14_00_0038b81c_ptr3 *) (((u8 *) object_ptr) + (-4));
        if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != ((u32 *) object_ptr)[-1])
        {
          if (item_ptr != 0)
          {
            item_ptr->s32_4 = item_ptr->s32_4 + 1;
          }
          record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
          if (record_ptr == 0)
          {
            label_2:
            GT_STORE_P(owner_ptr->ptr_0 , (Vtable_0038b81c_ptr3 *) item_ptr);

          }
          else
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, record_ptr->ptr_4);
            GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b14_00_0038b81c_tmp3 *) (((u8 *) node_ptr) + (-1)));
            if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr);
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, record_ptr->ptr_8);
              GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b14_00_0038b81c_tmp3 *) (((u8 *) node_ptr) + (-1)));
              if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr);
                goto label_2;
              }
              GT_STORE_P(owner_ptr->ptr_0 , (Vtable_0038b81c_ptr3 *) item_ptr);
            }
            else
            {
              GT_STORE_P(owner_ptr->ptr_0 , (Vtable_0038b81c_ptr3 *) item_ptr);
            }
          }
        }
        cursor = cursor + 1;
        target_ptr = (LocalView_p2r9g_b14_00_0038b81c_ptr4 *) (((u8 *) target_ptr) + (-16));
        object_ptr = (Arg2Object_af0a58 *) (((u8 *) object_ptr) + (-16));
      }
      while (GT_LOAD_P(void, frame.slot_40) != cursor);
    }
    object2->u32_0 = frame.slot_50;
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c) != GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object2->ptr_4))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[1] + 1;
      }
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object2->ptr_4);
      if ((owner_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, owner_ptr->ptr_4), GT_STORE_P(owner_ptr->ptr_4 , (LocalView_p2r9g_b14_00_0038b81c_tmp3 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr3, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (LocalView_p2r9g_b14_00_0038b81c_tmp3 *) (((u8 *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr3, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
        }
      }
      GT_STORE_P(object2->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c));
    }
    object2->u32_8 = frame.slot_48;
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44) != GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object2->ptr_c))
    {
      if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[1] + 1;
      }
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object2->ptr_c);
      if ((owner_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, owner_ptr->ptr_4), GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr3, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_ptr3, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
        }
      }
      GT_STORE_P(object2->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44));
    }
    if ((GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44) != 0) && ((item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[1], (void *) ((void *) (((void *) item_ptr) + (-1)))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_obj1, ((LocalView_p2r9g_b14_00_0038b81c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44));
      item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))[2], (void *) ((void *) (((void *) item_ptr) + (-1))));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_obj1, ((LocalView_p2r9g_b14_00_0038b81c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_44));
      }
    }
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c) == 0)
    {
      return;
    }
    item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[1], (void *) ((void *) ((void *) (((u8 *) item_ptr) + (-1)))));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      return;
    }
    GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_obj2, ((LocalView_p2r9g_b14_00_0038b81c_obj2 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c));
    item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))[2], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1)))));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_0038b81c_1, GT_LOAD_P(Vtable_0038b81c_obj2, ((LocalView_p2r9g_b14_00_0038b81c_obj2 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, frame.slot_4c));
      return;
    }
    return;
  }
  value = 0xfffffff;
  state = (((s32) ((__INTPTR_TYPE__) object_ptr)) - object->s32_0) >> 4;
  if (state == 0xfffffff)
  {
    FUN_1eba_00356ddc(gen_str_0049b5e8);
    state = 0xfffffff;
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
  cursor = (void *) ((__INTPTR_TYPE__) (status << 4));
  aux_ptr = (void *) FUN_00331da0(cursor);
  label_3:
  object_ptr = (void *) FUN_0038b7a0((void *) ((__INTPTR_TYPE__) object->s32_0), (void *) object2, aux_ptr);

  if (object_ptr != 0)
  {
    object_ptr->u32_0 = object3->u32_0;
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object3->ptr_4);
    GT_STORE_P(object_ptr->ptr_4 , (void *) node_ptr);
    if (node_ptr != 0)
    {
      node_ptr->s32_4 = node_ptr->s32_4 + 1;
    }
    object_ptr->u32_8 = object3->u32_8;
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object3->ptr_c);
    GT_STORE_P(object_ptr->ptr_c , (void *) node_ptr);
    if (node_ptr != 0)
    {
      node_ptr->s32_4 = node_ptr->s32_4 + 1;
    }
  }
  node_ptr = (void *) FUN_9ca3_0038b7a0(object2, GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object->ptr_4), ((void *) object_ptr) + 0x10, frame.slot_5f);
  FUN_0038b680(object->s32_0, GT_LOAD_P(LocalView_p2r9g_b14_00_0038b81c_tmp3, object->ptr_4), &frame.slot_60);
  if (object->s32_0 != 0)
  {
    FUN_af41_00331254(*((u32 *) (((u8 *) object) + 0x0)));
  }
  GT_STORE_P(object->ptr_8 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) aux_ptr)) + ((u32) ((__UINTPTR_TYPE__) cursor)))));
  GT_STORE_P(object->ptr_4 , (void *) node_ptr);
  GT_STORE_P(object->ptr_0 , (void *) ((void *) aux_ptr));
  return;
}
