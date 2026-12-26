/* GT PSP EBOOT 0x000fad3c - leaf helper */
#include "p2r9_b03_00.h"
void p2r9_p2r9_b03_00_000fad3c(Arg0Object_e5794e *object)
{
  Frame_000fad3c frame;
  void *cursor;
  LocalView_p2r9_b03_00_000fad3c_tmp2 *object_ptr;
  LocalView_p2r9_b03_00_000fad3c_ptr *item_ptr;
  LocalView_p2r9_b03_00_000fad3c_ptr2 *node_ptr;
  LocalView_p2r9_b03_00_000fad3c_ptr3 *record_ptr;
  FUN_000fa308(object);
  object_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, object->ptr_0);
  frame.slot_40 = 0x3200000;
  frame.slot_3c = 0x5a00000;
  FUN_0015f418(&frame.slot_38, &frame.slot_40);
  node_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34);
  record_ptr = (void *) (&object_ptr->ptr_14);
  object_ptr->u32_10 = frame.slot_38;
  if (((void *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34)) != GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr3, object_ptr->ptr_14))
  {
    if (GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34))[1] + 1;
    }
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, record_ptr->ptr_0);
    if (item_ptr == 0)
    {
      label_1:
      GT_STORE_P(record_ptr->ptr_0 , node_ptr);

    }
    else
    {
      cursor = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
        cursor = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          goto label_1;
        }
        GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_0 , GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34));
      }
    }
  }
  node_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_2c);
  record_ptr = (void *) (&object_ptr->ptr_1c);
  object_ptr->u32_18 = frame.slot_30;
  if (((void *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_2c)) != GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr3, object_ptr->ptr_1c))
  {
    if (GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_2c) == 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, record_ptr->ptr_0);
    }
    else
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_2c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_2c))[1] + 1;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, record_ptr->ptr_0);
    }
    if (item_ptr == 0)
    {
      label_2:
      GT_STORE_P(record_ptr->ptr_0 , node_ptr);

    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , ((void *) object_ptr) + (-1));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
        object_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , ((void *) object_ptr) + (-1));
        if (object_ptr == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr, item_ptr->ptr_0)->ptr_c)(item_ptr);
          goto label_2;
        }
        GT_STORE_P(record_ptr->ptr_0 , node_ptr);
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_0 , GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_2c));
      }
    }
    node_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_2c);
  }
  if (node_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , ((void *) object_ptr) + (-1));
    if (object_ptr != ((void *) 1))
    {
      node_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , ((void *) object_ptr) + (-1));
    if (object_ptr != ((void *) 1))
    {
      node_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34);
      goto label_3;
    }
    GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
  }
  node_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_ptr2, frame.slot_34);
  label_3:
  if ((node_ptr != 0) && ((object_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9_b03_00_000fad3c_tmp2 *) (((u8 *) object_ptr) + (-1))), object_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2r9_b03_00_000fad3c_tmp2, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9_b03_00_000fad3c_tmp2 *) (((u8 *) object_ptr) + (-1)));
    if (object_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_000fad3c_1, GT_LOAD_P(Vtable_000fad3c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
    }
  }

  object->u8_b = 1;
  return;
}
