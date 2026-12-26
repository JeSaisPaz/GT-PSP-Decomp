/* GT PSP EBOOT 0x000fab9c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fab9c(Arg0Object_ee9b39 *object, Arg1Object_96ecf3 *object2)
{
  LocalView_p2_b03_00_000fab9c_tmp *object_ptr;
  void *cursor;
  LocalView_p2_b03_00_000fab9c_ptr *item_ptr;
  LocalView_p2_b03_00_000fab9c_tmp3 *node_ptr;
  LocalView_p2_b03_00_000fab9c_ptr2 *record_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp, object->ptr_0);
  object_ptr->u32_10 = object2->u32_0;
  node_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp3, object2->ptr_4);
  record_ptr = (void *) (&object_ptr->ptr_14);
  if (((void *) node_ptr) != GT_LOAD_P(LocalView_p2_b03_00_000fab9c_ptr2, object_ptr->ptr_14))
  {
    if (node_ptr != 0)
    {
      node_ptr->s32_4 = node_ptr->s32_4 + 1;
    }
    item_ptr = (void *) GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp3, record_ptr->ptr_0);
    if (item_ptr == 0)
    {
      label_1:
      GT_STORE_P(record_ptr->ptr_0 , node_ptr);

    }
    else
    {
      cursor = GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000fab9c_1, GT_LOAD_P(Vtable_000fab9c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr, object2);
        cursor = GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000fab9c_1, GT_LOAD_P(Vtable_000fab9c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr, 0);
          goto label_1;
        }
        GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      }
    }
  }
  object_ptr->u32_18 = object2->u32_8;
  node_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp3, object2->ptr_c);
  record_ptr = (void *) (&object_ptr->ptr_1c);
  if (((void *) node_ptr) == GT_LOAD_P(LocalView_p2_b03_00_000fab9c_ptr2, object_ptr->ptr_1c))
    goto label_2;
  if (node_ptr == 0)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp3, record_ptr->ptr_0);
  }
  else
  {
    node_ptr->s32_4 = node_ptr->s32_4 + 1;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp3, record_ptr->ptr_0);
  }
  if (item_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp, item_ptr->ptr_4);
    GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1));
    if (object_ptr != ((void *) 1))
    {
      GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_000fab9c_1, GT_LOAD_P(Vtable_000fab9c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr, 0);
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000fab9c_tmp, item_ptr->ptr_8);
    GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
    if (object_ptr != ((void *) 1))
    {
      GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_000fab9c_1, GT_LOAD_P(Vtable_000fab9c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr, 0);
  }
  GT_STORE_P(record_ptr->ptr_0 , node_ptr);
  label_2:
  object->u8_b = 1;

  return;
}
