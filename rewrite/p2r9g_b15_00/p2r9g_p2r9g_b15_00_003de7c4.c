/* GT PSP EBOOT 0x003de7c4 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003de7c4(Arg0Object_69a1e5 *object)
{
  Frame_003de7c4 frame;
  LocalView_p2r9g_b15_00_003de7c4_ptr *object_ptr;
  LocalView_p2r9g_b15_00_003de7c4_tmp *item_ptr;
  LocalView_p2r9g_b15_00_003de7c4_ptr2 *node_ptr;
  LocalView_p2r9g_b15_00_003de7c4_ptr3 *record_ptr;
  void *cursor;
  void *aux_ptr;
  FUN_003dd3dc(frame.slot_38, object);
  GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_object, object->ptr_0)->ptr_c)(object, 0);
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (item_ptr == ((void *) ((__INTPTR_TYPE__) 0x4a)))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003de7c4_1, object->ptr_8)->s32_a8 == 0)
    {
      object->s32_60 = GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003de7c4_1, object->ptr_8)->s32_b8;
      object_ptr = (void *) FUN_91c7_0015e4ec(((void *) object) + 0x40);
      item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      cursor = (void *) GT_LOAD_P(void, object->voidptr_60);
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_5c);
      if (item_ptr == 0)
      {
        GT_STORE_P(frame.slot_40 , 0);
        GT_STORE_P(frame.slot_3c , 0);
      }
      else
      {
        FUN_1eba_00330888(((void *) item_ptr) + 0x6c);
        GT_STORE_P(frame.slot_40 , (void *) FUN_10c2_00328b18(((void *) item_ptr) + 8, cursor, aux_ptr));
        FUN_00330b24(((void *) item_ptr) + 0x6c);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_ptr2, object_ptr->ptr_4);
        item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        if (node_ptr != 0)
        {
          GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
          object_ptr = (void *) (&node_ptr->ptr_4);
          object_ptr->s32_0 = object_ptr->s32_0 + 1;
          object_ptr->s32_0 = object_ptr->s32_0 + 1;
        }
        GT_STORE_P(frame.slot_3c , (void *) FUN_0035e344(0x18));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c)->ptr_0 , (void *) gen_tbl_004bef90);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[3], (void *) GT_LOAD_P(void, frame.slot_40));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[4], (void *) ((void *) item_ptr));
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[5], (void *) ((void *) node_ptr));
        if (node_ptr != 0)
        {
          GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, node_ptr->ptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, node_ptr->ptr_8);
            GT_STORE_P(node_ptr->ptr_8 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
            }
          }
        }
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c) == 0)
        {
          aux_ptr = ((void *) item_ptr) + 0x6c;
          FUN_1eba_00330888(aux_ptr);
          FUN_00328e7c((LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + 8), GT_LOAD_P(void, frame.slot_40));
          cursor = (void *) FUN_003291a8((LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + 8));
          if (cursor == GT_LOAD_P(void, item_ptr->voidptr_68))
          {
            FUN_00330ca0(aux_ptr);
          }
          FUN_b73d_00330b24(aux_ptr);
        }
        if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, GT_LOAD_P(void, frame.slot_40));
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, GT_LOAD_P(void, frame.slot_40));
          }
        }
        FUN_0038a380(&frame.slot_3c, GT_LOAD_P(void, frame.slot_40), GT_LOAD_P(void, frame.slot_40));
        if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
          }
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c);
      node_ptr = (LocalView_p2r9g_b15_00_003de7c4_ptr2 *) (((u8 *) object) + 104);
      GT_STORE_P(object->ptr_64 , (void *) GT_LOAD_P(void, frame.slot_40));
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c) != GT_LOAD_P(void, object->voidptr_68))
      {
        if (GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c) == 0)
        {
          record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        else
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[1] + 1;
          record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
        }
        if (record_ptr == 0)
        {
          label_1:
          GT_STORE_P(node_ptr->ptr_0 , (Vtable_003de7c4_ptr2 *) object_ptr);

        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, record_ptr->ptr_4);
          GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003de7c4_1, GT_LOAD_P(Vtable_003de7c4_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, record_ptr->ptr_8);
            GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003de7c4_tmp *) (((u8 *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_003de7c4_1, GT_LOAD_P(Vtable_003de7c4_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr);
              goto label_1;
            }
            GT_STORE_P(node_ptr->ptr_0 , (Vtable_003de7c4_ptr2 *) object_ptr);
          }
          else
          {
            GT_STORE_P(node_ptr->ptr_0 , (Vtable_003de7c4_ptr2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c));
          }
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c);
      if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c) != 0) && ((item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1))))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003de7c4_1, GT_LOAD_P(Vtable_003de7c4_obj1, ((LocalView_p2r9g_b15_00_003de7c4_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_3c));
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003de7c4_1, GT_LOAD_P(Vtable_003de7c4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      object->s32_4 = 0x5c;
      FUN_002bc448(object, (void *) ((__INTPTR_TYPE__) object->s32_64), object->s32_60, frame.slot_38);
      goto label_2;
    }
  }
  else
  {
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 0x5c)))
    {
      if (item_ptr == 0)
      {
        FUN_a1f6_002bc4b4(object, 0, object->s32_50, 1, 0);
        object->s32_4 = 0x4a;
        GT_LOAD_FN(Vcall_003de7c4_4, GT_LOAD_P(Vtable_003de7c4_object, object->ptr_0)->ptr_c)(object, frame.slot_38);
        GT_LOAD_FN(Vcall_003de7c4_2, GT_LOAD_P(Vtable_003de7c4_obj2, ((LocalView_p2r9g_b15_00_003de7c4_obj2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003de7c4_1, object->ptr_8)))->ptr_0)->ptr_8)(((LocalView_p2r9g_b15_00_003de7c4_obj2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003de7c4_1, object->ptr_8))));
      }
      else
      {
      }
      goto label_2;
    }
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003de7c4_1, object->ptr_8)->s32_a8 != 0)
      goto label_2;
    GT_LOAD_FN(Vcall_003de7c4_3, object->ptr_54)(((Arg0Object_69a1e5 *) ((void *) object + 0x64)), object->s32_58);
  }
  label_2:
  if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34) != 0) && ((item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1))))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003de7c4_1, GT_LOAD_P(Vtable_003de7c4_obj3, ((LocalView_p2r9g_b15_00_003de7c4_obj3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34));
    item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34))[2], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1)))));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003de7c4_1, GT_LOAD_P(Vtable_003de7c4_obj3, ((LocalView_p2r9g_b15_00_003de7c4_obj3 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b15_00_003de7c4_tmp, frame.slot_34));
    }
  }

  return;
}
