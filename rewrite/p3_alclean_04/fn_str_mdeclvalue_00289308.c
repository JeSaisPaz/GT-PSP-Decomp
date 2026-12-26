/* GT PSP EBOOT 0x00289308 - leaf helper */
#include "p3_alclean_04.h"
void *fn_str_mdeclvalue_00289308(void *value, Arg1Object_379073 *value2, Arg2Object_fae2f0 *object3, void *value4, s32 value5)
{
  Frame_00289308 frame;
  LocalView_p3_alclean_04_00289308_ptr *object_ptr;
  void *aux_ptr;
  LocalView_p3_alclean_04_00289308_tmp2 *item_ptr;
  LocalView_p3_alclean_04_00289308_tmp3 *node_ptr;
  u32 result;
  item_ptr = GT_LOAD_P(LocalView_p3_alclean_04_00289308_tmp2, object3->ptr_0);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004add54);
  }
  item_ptr = FUN_00427010(((void *) item_ptr) + 0x24, value4);
  node_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_04_00289308_tmp2, object3->ptr_0);
  if (node_ptr == 0)
  {
    FUN_00257b7c(gen_str_004add54);
  }
  if ((((void *) node_ptr) + 0x28) != item_ptr)
  {
    if (value5 == 8)
    {
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_04_00289308_tmp2, object3->ptr_0);
    }
    else
    {
      node_ptr = GT_LOAD_P(LocalView_p3_alclean_04_00289308_tmp3, item_ptr->ptr_14);
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004add60);
      }
      if (node_ptr->s32_14 != 8)
      {
        thunk_FUN_03b0_00257a78(value, &item_ptr->ptr_14);
        return value;
      }
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_04_00289308_tmp2, object3->ptr_0);
    }
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004add54);
    }
    FUN_002aa5f0(item_ptr, value4);
  }
  FUN_00257ab8(frame.slot_40, gen_arrs32_004f2ed8);
  if ((value5 == 5) || (value5 == 1))
  {
    aux_ptr = GT_LOAD_P(void, value2->voidptr_78);
    object_ptr = FUN_00257c20(0x48, 4);
    FUN_002aabf0(object_ptr, object3, value4, value5, ((void *) value2) + 0x74, aux_ptr);
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d1618);
    GT_STORE_P(object_ptr->ptr_34 , (void *) (&object_ptr->u32_28));
    object_ptr->u32_38 = 0;
    object_ptr->u32_28 = 0;
    object_ptr->u32_2c = 0;
    GT_STORE_P(object_ptr->ptr_30 , (void *) (&object_ptr->u32_28));
    object_ptr->u32_44 = 0;
    object_ptr->u32_3c = 0;
    object_ptr->u32_40 = 0;
    GT_STORE_P(frame.slot_4c , object_ptr);
    thunk_FUN_32e0_00257ab8(&frame.slot_44, &frame.slot_4c);
    if (frame.slot_40 != (&frame.slot_44))
    {
      FUN_70d5_00257ad8(frame.slot_40, frame.slot_44);
    }
    FUN_002579ec(&frame.slot_44);
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_04_00289308_tmp2, object3->ptr_0);
  }
  else
  {
    result = value2->u32_78;
    aux_ptr = FUN_00257c20(0x24, 4);
    FUN_002aab30(aux_ptr, object3, value4, value5, (Arg1Object_379073 *) (((u8 *) value2) + 0x74), result);
    GT_STORE_P(frame.slot_50 , aux_ptr);
    FUN_6c6e_00257ab8(&frame.slot_48, &frame.slot_50);
    FUN_70d5_00257ad8(frame.slot_40, frame.slot_48);
    FUN_002579ec(&frame.slot_48);
    item_ptr = GT_LOAD_P(LocalView_p3_alclean_04_00289308_tmp2, object3->ptr_0);
  }
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004add54);
  }
  FUN_002aa678(item_ptr, value4, frame.slot_40);
  thunk_FUN_03b0_00257a78(value, frame.slot_40);
  FUN_002579ec(frame.slot_40);
  return value;
}
