/* GT PSP EBOOT 0x003d123c - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d123c(Arg0Object_56b152 *object)
{
  s32 *aux_ptr;
  LocalView_p2r5_b15_00_003d123c_ptr2 *object_ptr;
  LocalView_p2r5_b15_00_003d123c_tmp *item_ptr;
  LocalView_p2r5_b15_00_003d123c_ptr3 *node_ptr;
  item_ptr = GT_LOAD_P(LocalView_p2r5_b15_00_003d123c_tmp, object->ptr_10);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1570);
  FUN_00330888(item_ptr);
  if (item_ptr->s32_2c == 0)
  {
    FUN_00330b24(item_ptr);
    object_ptr = GT_LOAD_P(void, item_ptr->voidptr_38);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003d123c_1, GT_LOAD_P(Vtable_003d123c_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, GT_LOAD_P(void, item_ptr->voidptr_34));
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
      GT_LOAD_FN(Vcall_003d123c_2, GT_LOAD_P(Vtable_003d123c_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
    }
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003d123c_1, GT_LOAD_P(Vtable_003d123c_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, node_ptr);
    }
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb488);
  FUN_00360654(object);
  return;
}
