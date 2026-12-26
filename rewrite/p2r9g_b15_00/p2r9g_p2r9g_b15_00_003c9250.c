/* GT PSP EBOOT 0x003c9250 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003c9250(VtableObject_p2r9g_b15_00_004c1454 *object)
{
  s32 *aux_ptr;
  VtableObject_p2r9g_b15_00_004c1454 *object_ptr;
  VtableObject_p2r9g_b15_00_004c1454 *item_ptr;
  VtableObject_p2r9g_b15_00_004c1454 *node_ptr;
  item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_4);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c0310);
  FUN_1eba_00330888(item_ptr);
  if ((item_ptr->s32_2c != 0) && (item_ptr->s8_30 == '\0'))
  {
    item_ptr->u8_30 = 1;
    FUN_00330b2c(item_ptr);
    item_ptr->u8_30 = 0;
  }
  FUN_00330b24(item_ptr);
  FUN_003b80a0(((void *) object) + 0x540);
  node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_53c);
  if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
    item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
    }
  }
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_52c);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_003c8de4_2, GT_LOAD_P(Vtable_003c8de4_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, GT_LOAD_P(void, object->voidptr_528));
    object->u32_52c = 0;
    object->u32_528 = 0;
  }
  GT_STORE_P(object->ptr_74 , (void *) gen_tbl_004c1454);
  GT_STORE_P(object->ptr_70 , (void *) gen_tbl_004c1438);
  node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_38);
  GT_STORE_P(object->ptr_74 , (void *) gen_tbl_004c0320);
  GT_STORE_P(object->ptr_70 , (void *) gen_tbl_004d3118);
  GT_STORE_P(object->ptr_6c , (void *) gen_tbl_004c0338);
  GT_STORE_P(object->ptr_3c , (void *) gen_tbl_004c0358);
  if (node_ptr == 0)
  {
    label_1:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_2c);

  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_1;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_2c);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_2c);
    }
  }
  if (node_ptr == 0)
  {
    label_2:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_1c);

  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (VtableObject_p2r9g_b15_00_004c1454 *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_2;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_1c);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_1c);
    }
  }
  if (node_ptr == 0)
  {
    label_3:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_14);

  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (VtableObject_p2r9g_b15_00_004c1454 *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (VtableObject_p2r9g_b15_00_004c1454 *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_3;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_14);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_14);
    }
  }
  if (node_ptr == 0)
  {
    label_4:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_c);

  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (VtableObject_p2r9g_b15_00_004c1454 *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (VtableObject_p2r9g_b15_00_004c1454 *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_4;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_c);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_c);
    }
  }
  if (node_ptr != 0)
  {
    item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (VtableObject_p2r9g_b15_00_004c1454 *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_4);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
    item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (VtableObject_p2r9g_b15_00_004c1454 *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_4);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
  }
  item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b15_00_004c1454, object->ptr_4);
  label_5:
  FUN_73c9_00330888(item_ptr);

  if (item_ptr->s32_2c == 0)
  {
    FUN_00330b24(item_ptr);
    object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_38);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003c8de4_2, GT_LOAD_P(Vtable_003c8de4_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, GT_LOAD_P(void, item_ptr->voidptr_34));
      item_ptr->u32_38 = 0;
      item_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(item_ptr);
    FUN_00360654(item_ptr);
  }
  else
  {
    object_ptr = 0;
    node_ptr = 0;
    item_ptr->s32_2c = item_ptr->s32_2c + (-1);
    if (item_ptr->s32_2c == 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_38);
        item_ptr->u32_34 = 0;
        item_ptr->u32_38 = 0;
        node_ptr = (void *) aux_ptr;
      }
      if (item_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(item_ptr);
      }
    }
    FUN_00330b24(item_ptr);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003c8de4_1, GT_LOAD_P(Vtable_003c8de4_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
    }
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003c8de4_2, GT_LOAD_P(Vtable_003c8de4_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, node_ptr);
    }
  }
  FUN_00360654(object);
  return;
}
