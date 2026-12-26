/* GT PSP EBOOT 0x0009a9f4 - leaf helper */
#include "p2r5_b02_00.h"
void p2r5_p2r5_b02_00_0009a9f4(Arg0Object_e3543b *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  s32 *aux_ptr;
  LocalView_p2r5_b02_00_0009a9f4_ptr2 *object_ptr;
  LocalView_p2r5_b02_00_0009a9f4_tmp *item_ptr;
  LocalView_p2r5_b02_00_0009a9f4_ptr3 *node_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be420);
  object_ptr = GT_LOAD_P(void, object->voidptr_34);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0009a9f4_1, GT_LOAD_P(Vtable_0009a9f4_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, GT_LOAD_P(void, object->voidptr_30), gt_ptr_from_u32(value3), fvalue4);
    object->u32_34 = 0;
    object->u32_30 = 0;
  }
  FUN_000964f0(((void *) object) + 0x28);
  item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, object->ptr_24);
  FUN_00330888(item_ptr);
  if (item_ptr->s32_2c == 0)
  {
    FUN_00330b24(item_ptr);
    object_ptr = GT_LOAD_P(void, item_ptr->voidptr_38);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0009a9f4_1, GT_LOAD_P(Vtable_0009a9f4_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, GT_LOAD_P(void, item_ptr->voidptr_34), 0, 0.0f);
      item_ptr->u32_38 = 0;
      item_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(item_ptr);
    FUN_00360654(item_ptr);
    node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_20);
  }
  else
  {
    object_ptr = 0;
    node_ptr = 0;
    item_ptr->s32_2c = item_ptr->s32_2c + (-1);
    if (item_ptr->s32_2c == 0)
    {
      aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        object_ptr = GT_LOAD_P(void, item_ptr->voidptr_38);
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
      GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
    }
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0009a9f4_1, GT_LOAD_P(Vtable_0009a9f4_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, node_ptr, 0, 0.0f);
    }
    node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_20);
  }
  if (node_ptr == 0)
  {
    label_1:
    node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_18);

  }
  else
  {
    item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , ((void *) item_ptr) + (-1));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
      if (item_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_1;
      }
      node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_18);
    }
    else
    {
      node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_18);
    }
  }
  if (node_ptr == 0)
  {
    label_2:
    node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_10);

  }
  else
  {
    item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , ((void *) item_ptr) + (-1));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
      if (item_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_2;
      }
      node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_10);
    }
    else
    {
      node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_10);
    }
  }
  if (node_ptr != 0)
  {
    item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , ((void *) item_ptr) + (-1));
    if (item_ptr != ((void *) 1))
    {
      node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_8);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
    item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r5_b02_00_0009a9f4_tmp *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr != ((void *) 1))
    {
      node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_8);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr);
  }
  node_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_ptr3, object->ptr_8);
  label_3:
  if ((node_ptr != 0) && ((item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r5_b02_00_0009a9f4_tmp *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
    item_ptr = GT_LOAD_P(LocalView_p2r5_b02_00_0009a9f4_tmp, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r5_b02_00_0009a9f4_tmp *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0009a9f4_2, GT_LOAD_P(Vtable_0009a9f4_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr);
    }
  }

  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be4f0);
  return;
}
