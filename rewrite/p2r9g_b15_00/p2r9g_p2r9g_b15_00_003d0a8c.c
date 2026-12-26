/* GT PSP EBOOT 0x003d0a8c - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d0a8c(Arg0Object_9ce44c *object)
{
  Frame_003d0a8c frame;
  LocalView_p2r9g_b15_00_003d0a8c_ptr *object_ptr;
  LocalView_p2r9g_b15_00_003d0a8c_tmp *item_ptr;
  LocalView_p2r9g_b15_00_003d0a8c_ptr2 *node_ptr;
  LocalView_p2r9g_b15_00_003d0a8c_ptr3 *record_ptr;
  LocalView_p2r9g_b15_00_003d0a8c_tmp2 *owner_ptr;
  void *aux_ptr;
  FUN_003cfc3c(frame.slot_38, object);
  GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_object, object->ptr_0)->ptr_c)(object, 0);
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (item_ptr != ((void *) ((__INTPTR_TYPE__) 0xfa)))
  {
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 0x107)))
    {
      if (item_ptr == 0)
      {
        FUN_002bc4b4(object, 0, ((void *) object) + 0x3c, 1, 0);
        object->s32_4 = 0xfa;
        GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_object, object->ptr_0)->ptr_c)(object, frame.slot_38);
        GT_LOAD_FN(Vcall_003d0a8c_1, GT_LOAD_P(Vtable_003d0a8c_obj1, ((LocalView_p2r9g_b15_00_003d0a8c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d0a8c_1, object->ptr_8))->ptr_0)->ptr_8)(((LocalView_p2r9g_b15_00_003d0a8c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d0a8c_1, object->ptr_8)));
      }
      else
      {
      }
      goto label_1;
    }
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d0a8c_1, object->ptr_8)->s32_a8 != 0)
      goto label_1;
    FUN_002f371c(GT_LOAD_P(u32, object->ptr_80), 0);
    FUN_002f3b0c(GT_LOAD_P(u32, object->ptr_80), 0xffffffff);
    item_ptr = (void *) GT_LOAD_P(void, object->voidptr_38);
    GT_STORE_P(item_ptr->ptr_13c , (void *) GT_LOAD_P(u32, object->ptr_80));
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp2, object->ptr_84);
    object_ptr = (void *) (&item_ptr->ptr_140);
    if (((void *) owner_ptr) != GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_ptr, item_ptr->ptr_140))
    {
      if (owner_ptr == 0)
      {
        node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      }
      else
      {
        owner_ptr->s32_4 = owner_ptr->s32_4 + 1;
        node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      }
      if (node_ptr == 0)
      {
        label_2:
        GT_STORE_P(object_ptr->ptr_0 , (Vtable_003d0a8c_ptr *) owner_ptr);

      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_4);
        GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
            goto label_2;
          }
          GT_STORE_P(object_ptr->ptr_0 , (Vtable_003d0a8c_ptr *) owner_ptr);
        }
        else
        {
          GT_STORE_P(object_ptr->ptr_0 , (Vtable_003d0a8c_ptr *) owner_ptr);
        }
      }
    }
    label_3:
    goto label_1;

  }
  if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d0a8c_1, object->ptr_8)->s32_a8 != 0)
    goto label_3;
  object->s32_7c = GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d0a8c_1, object->ptr_8)->s32_b8;
  object_ptr = (void *) FUN_0015e4ec(object->s32_38 + 4);
  item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
  owner_ptr = (void *) GT_LOAD_P(void, object->voidptr_7c);
  if (item_ptr == 0)
  {
    GT_STORE_P(frame.slot_40 , 0);
    GT_STORE_P(frame.slot_3c , 0);
  }
  else
  {
    FUN_1eba_00330888(((void *) item_ptr) + 0x6c);
    GT_STORE_P(frame.slot_40 , (void *) FUN_035d_00328b18(((void *) item_ptr) + 8, owner_ptr, 0x80));
    FUN_00330b24((LocalView_p2r9g_b15_00_003d0a8c_tmp *) (((u8 *) item_ptr) + 0x6c));
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, object_ptr->ptr_4);
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    if (node_ptr != 0)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
      object_ptr = (LocalView_p2r9g_b15_00_003d0a8c_ptr *) (((u8 *) node_ptr) + 4);
      object_ptr->s32_0 = object_ptr->s32_0 + 1;
      object_ptr->s32_0 = object_ptr->s32_0 + 1;
    }
    GT_STORE_P(frame.slot_3c , (void *) FUN_0035e344(0x18));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c)->ptr_0 , (void *) gen_tbl_004bef90);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[3], (void *) GT_LOAD_P(void, frame.slot_40));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[4], (void *) ((void *) item_ptr));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[5], (void *) ((void *) node_ptr));
    if (node_ptr != 0)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_4);
      GT_STORE_P(node_ptr->ptr_4 , (void *) (((u8 *) owner_ptr) + (-1)));
      if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) owner_ptr)) + (-1))));
        if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
        }
      }
    }
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c) == 0)
    {
      aux_ptr = (LocalView_p2r9g_b15_00_003d0a8c_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + 0x6c));
      FUN_1eba_00330888(aux_ptr);
      FUN_00328e7c((LocalView_p2r9g_b15_00_003d0a8c_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + 8)), GT_LOAD_P(void, frame.slot_40));
      owner_ptr = (void *) FUN_003291a8((LocalView_p2r9g_b15_00_003d0a8c_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + 8)));
      if (owner_ptr == GT_LOAD_P(void, item_ptr->voidptr_68))
      {
        FUN_00330ca0(aux_ptr);
      }
      FUN_b73d_00330b24(aux_ptr);
    }
    if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003d0a8c_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + (-1)))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, GT_LOAD_P(void, frame.slot_40));
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003d0a8c_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + (-1))));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, GT_LOAD_P(void, frame.slot_40));
      }
    }
    FUN_0038a380(&frame.slot_3c, GT_LOAD_P(void, frame.slot_40), GT_LOAD_P(void, frame.slot_40));
    if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003d0a8c_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + (-1)))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003d0a8c_3, GT_LOAD_P(Vtable_003d0a8c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
      }
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c);
  if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[1] + 1;
  }
  GT_STORE_P(object->ptr_80 , (void *) GT_LOAD_P(void, frame.slot_40));
  node_ptr = (void *) (((Arg0Object_9ce44c *) ((void *) object + 0x84)));
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp2, object->ptr_84)))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c) == 0)
    {
      record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    }
    else
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[1] + 1;
      record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    }
    if (record_ptr == 0)
    {
      label_4:
      GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d0a8c_ptr2 *) ((void *) object_ptr));

    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
          goto label_4;
        }
        GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d0a8c_ptr2 *) ((void *) object_ptr));
      }
      else
      {
        GT_STORE_P(node_ptr->ptr_0 , (Vtable_003d0a8c_ptr2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c));
      }
    }
  }
  if ((object_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, object_ptr->ptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c);
  if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c) != 0) && ((item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1))))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_obj2, ((LocalView_p2r9g_b15_00_003d0a8c_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_3c));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  object->s32_4 = 0x107;
  FUN_002bc448(object, GT_LOAD_P(u32, object->ptr_80), object->s32_7c, frame.slot_38);
  label_1:
  if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34) != 0) && ((item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1))))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_obj3, ((LocalView_p2r9g_b15_00_003d0a8c_obj3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34));
    item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34))[2], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1)))));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003d0a8c_2, GT_LOAD_P(Vtable_003d0a8c_obj3, ((LocalView_p2r9g_b15_00_003d0a8c_obj3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b15_00_003d0a8c_tmp, frame.slot_34));
    }
  }

  return;
}
