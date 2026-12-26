/* GT PSP EBOOT 0x003baa18 - leaf helper */
#include "p2_b14_01.h"
void gen_p2_b14_01_003baa18(Arg0Object_9eba0d *object)
{
  Frame_003baa18 frame;
  LocalView_p2_b14_01_003baa18_ptr *object_ptr;
  s32 state;
  LocalView_p2_b14_01_003baa18_ptr2 *item_ptr;
  u8 *cursor;
  s32 *aux_ptr;
  LocalView_p2_b14_01_003baa18_ptr4 *node_ptr;
  s32 *temp_ptr;
  u64 result;
  temp_ptr = GT_LOAD_P(void, object->voidptr_0);
  do
  {
    do
    {
      object_ptr = (void *) temp_ptr;
      if (((void *) object_ptr) == object)
      {
        return;
      }
      temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
    }
    while ((object_ptr->s8_14 != '\0') || ((GT_LOAD_P(LocalView_p2_b14_01_003baa18_ptr2, object_ptr->ptr_10) != 0) && (GT_LOAD_P(LocalView_p2_b14_01_003baa18_ptr2, object_ptr->ptr_10)->s32_4 != 0)));
    FUN_00358094(object_ptr);
    item_ptr = 0;
    node_ptr = GT_LOAD_P(LocalView_p2_b14_01_003baa18_ptr4, object_ptr->ptr_18);
    while (1)
    {
      if (node_ptr == 0)
        break;
      aux_ptr = GT_LOAD_P(void, node_ptr->voidptr_4);
      GT_STORE_P(frame.slot_4c , node_ptr);
      GT_STORE_P(frame.slot_48 , item_ptr);
      result = FUN_003b91b8(&object_ptr->ptr_18, &frame.slot_4c);
      frame.slot_44 = result;
      frame.slot_30 = result;
      GT_LOAD_FN(Vcall_003baa18_1, GT_LOAD_P(Vtable_003baa18_ptr4, node_ptr->ptr_0)->ptr_4)(node_ptr);
      item_ptr = (void *) node_ptr;
      node_ptr = (void *) aux_ptr;
    }

    item_ptr = GT_LOAD_P(LocalView_p2_b14_01_003baa18_ptr2, object_ptr->ptr_10);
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
        GT_LOAD_FN(Vcall_003baa18_2, GT_LOAD_P(Vtable_003baa18_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        goto label_1;
      }
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
    }
    if ((cursor + (-0xc)) != gen_arru8_00571298)
    {
      state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
      if (state < 1)
      {
        thunk_FUN_00331254(cursor + (-0xc), frame.slot_50);
      }
    }
    FUN_1eba_00331254(object_ptr);
  }
  while (1);
}
