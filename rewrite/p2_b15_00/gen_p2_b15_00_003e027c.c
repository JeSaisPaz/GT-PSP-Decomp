/* GT PSP EBOOT 0x003e027c - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003e027c(Arg0Object_dd01d7 *object)
{
  Frame_003e027c frame;
  LocalView_p2_b15_00_003e027c_ptr *object_ptr;
  s32 state;
  LocalView_p2_b15_00_003e027c_ptr2 *item_ptr;
  u8 *cursor;
  s32 *aux_ptr;
  LocalView_p2_b15_00_003e027c_ptr4 *node_ptr;
  s32 *temp_ptr;
  u64 result;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003e027c_ptr, object->ptr_0);
  do
  {
    if (((void *) object_ptr) == object)
    {
      return;
    }
    temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
    item_ptr = 0;
    node_ptr = GT_LOAD_P(LocalView_p2_b15_00_003e027c_ptr4, object_ptr->ptr_18);
    while (1)
    {
      if (node_ptr == 0)
        break;
      aux_ptr = GT_LOAD_P(void, node_ptr->voidptr_4);
      GT_STORE_P(frame.slot_5c , node_ptr);
      GT_STORE_P(frame.slot_58 , item_ptr);
      result = FUN_003b91b8(&object_ptr->ptr_18, &frame.slot_5c);
      frame.slot_54 = result;
      frame.slot_40 = result;
      GT_LOAD_FN(Vcall_003e027c_1, GT_LOAD_P(Vtable_003e027c_ptr4, node_ptr->ptr_0)->ptr_4)(node_ptr);
      item_ptr = (void *) node_ptr;
      node_ptr = (void *) aux_ptr;
    }

    item_ptr = GT_LOAD_P(LocalView_p2_b15_00_003e027c_ptr2, object_ptr->ptr_10);
    if (item_ptr == 0)
    {
      label_1:
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);

    }
    else
    {
      cursor = GT_LOAD_P(void, item_ptr->voidptr_8);
      GT_STORE_P(item_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003e027c_2, GT_LOAD_P(Vtable_003e027c_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        goto label_1;
      }
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    }
    if ((cursor + (-0xc)) != gen_arru8_00571298)
    {
      state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
      if (state < 1)
      {
        thunk_FUN_00331254(cursor + (-0xc), frame.slot_60);
      }
    }
    FUN_1eba_00331254(object_ptr);
    object_ptr = (void *) temp_ptr;
  }
  while (1);
}
