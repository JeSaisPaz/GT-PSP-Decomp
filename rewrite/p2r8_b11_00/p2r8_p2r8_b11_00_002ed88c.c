/* GT PSP EBOOT 0x002ed88c - leaf helper */
#include "p2r8_b11_00.h"
void p2r8_p2r8_b11_00_002ed88c(Arg0Object_ec5024 *value, Arg1Object_82e101 *object2, u32 value3, u32 value4, u8 value5, u8 value6)
{
  s32 offset;
  u32 word;
  LocalView_p2r8_b11_00_002ed88c_tmp3 *object_ptr;
  LocalView_p2r8_b11_00_002ed88c_ptr *item_ptr;
  LocalView_p2r8_b11_00_002ed88c_ptr2 *node_ptr;
  LocalView_p2r8_b11_00_002ed88c_ptr3 *record_ptr;
  s32 state;
  object_ptr = GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4);
  offset = object_ptr->s32_298;
  object_ptr->s32_298 = offset + 1;
  item_ptr = GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_ptr, object2->ptr_4);
  object_ptr = ((void *) object_ptr) + (offset * 0x14);
  word = object2->u32_0;
  if (item_ptr != 0)
  {
    item_ptr->s32_4 = item_ptr->s32_4 + 1;
    item_ptr->s32_4 = item_ptr->s32_4 + 1;
  }
  object_ptr->u32_18 = word;
  record_ptr = (void *) (&object_ptr->ptr_1c);
  if (((void *) item_ptr) != GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_ptr3, object_ptr->ptr_1c))
  {
    if (item_ptr == 0)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_ptr, record_ptr->ptr_0);
    }
    else
    {
      item_ptr->s32_4 = item_ptr->s32_4 + 1;
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_ptr, record_ptr->ptr_0);
    }
    if (node_ptr == 0)
    {
      label_1:
      GT_STORE_P(record_ptr->ptr_0 , item_ptr);

    }
    else
    {
      offset = node_ptr->s32_4;
      node_ptr->s32_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_002ed88c_2, GT_LOAD_P(Vtable_002ed88c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
        offset = node_ptr->s32_8;
        node_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_002ed88c_2, GT_LOAD_P(Vtable_002ed88c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0, 0, 0);
          goto label_1;
        }
        GT_STORE_P(record_ptr->ptr_0 , item_ptr);
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_0 , item_ptr);
      }
    }
  }
  object_ptr->u8_29 = value6;
  object_ptr->u8_28 = value5;
  object_ptr->u32_24 = value4;
  object_ptr->u32_20 = value3;
  if (item_ptr != 0)
  {
    node_ptr = (void *) (&item_ptr->s32_4);
    object_ptr = (void *) GT_LOAD_P(Vtable_002ed88c_ptr2, node_ptr->ptr_0);
    GT_STORE_P(node_ptr->ptr_0 , (void *) ((Vtable_002ed88c_ptr2 *) (((void *) object_ptr) + (-1))));
    if (object_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_002ed88c_2, GT_LOAD_P(Vtable_002ed88c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr, 0, 0, 0);
      object_ptr = GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, item_ptr->ptr_8);
      GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_002ed88c_3, GT_LOAD_P(Vtable_002ed88c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
      }
    }
    object_ptr = (void *) GT_LOAD_P(Vtable_002ed88c_ptr2, node_ptr->ptr_0);
    GT_STORE_P(node_ptr->ptr_0 , (void *) ((Vtable_002ed88c_ptr2 *) (((void *) object_ptr) + (-1))));
    if (object_ptr != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_002ed88c_2, GT_LOAD_P(Vtable_002ed88c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr, 0, 0, 0);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, item_ptr->ptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (LocalView_p2r8_b11_00_002ed88c_tmp3 *) (((u8 *) object_ptr) + (-1)));
    if (object_ptr != ((void *) 1))
    {
      object_ptr = GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_002ed88c_3, GT_LOAD_P(Vtable_002ed88c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
  }
  object_ptr = GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4);
  label_2:
  object_ptr->u32_29c = value3 | object_ptr->u32_29c;

  state = GT_LOAD_FN(Vcall_002ed88c_1, GT_LOAD_P(Vtable_002ed88c_obj1, ((LocalView_p2r8_b11_00_002ed88c_obj1 *) GT_LOAD_P(void, object2->voidptr_0))->ptr_0)->ptr_c)(((LocalView_p2r8_b11_00_002ed88c_obj1 *) GT_LOAD_P(void, object2->voidptr_0)));
  if (state < 1)
  {
    GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4)->u32_2a0 = value3 | GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4)->u32_2a0;
    item_ptr = GT_LOAD_P(void, object2->voidptr_0);
  }
  else
  {
    item_ptr = GT_LOAD_P(void, object2->voidptr_0);
  }
  state = GT_LOAD_FN(Vcall_002ed88c_3, GT_LOAD_P(Vtable_002ed88c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
  if (state < 2)
  {
    GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4)->u32_2a4 = value3 | GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4)->u32_2a4;
    item_ptr = GT_LOAD_P(void, object2->voidptr_0);
  }
  else
  {
    item_ptr = GT_LOAD_P(void, object2->voidptr_0);
  }
  state = GT_LOAD_FN(Vcall_002ed88c_3, GT_LOAD_P(Vtable_002ed88c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
  if (state < 3)
  {
    GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4)->u32_2a8 = value3 | GT_LOAD_P(LocalView_p2r8_b11_00_002ed88c_tmp3, value->ptr_4)->u32_2a8;
  }
  return;
}
