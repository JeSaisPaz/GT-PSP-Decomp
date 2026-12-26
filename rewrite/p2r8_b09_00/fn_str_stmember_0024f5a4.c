/* GT PSP EBOOT 0x0024f5a4 - leaf helper */
#include "p2r8_b09_00.h"
void fn_str_stmember_0024f5a4(Arg0Object_df22c2 *value, u32 *object2, void *value3, s32 value4, u32 value5)
{
  Frame_0024f5a4 frame;
  void *aux_ptr;
  LocalView_p2r8_b09_00_0024f5a4_ptr *object_ptr;
  u8 *cursor;
  LocalView_p2r8_b09_00_0024f5a4_tmp3 *item_ptr;
  s32 *temp_ptr;
  void *call_ptr;
  if (value->s32_54 < 0)
  {
    thunk_FUN_422e_0024ea98(&frame.slot_50, value3);
    if ((-1) < value4)
    {
      aux_ptr = FUN_00257c20(0x44, 4);
      FUN_0025770c(aux_ptr, &frame.slot_50, value4);
      GT_STORE_P(frame.slot_58 , aux_ptr);
      thunk_FUN_00257ab8(&frame.slot_54, &frame.slot_58);
      if ((&frame.slot_50) != (&frame.slot_54))
      {
        FUN_00257ad8(&frame.slot_50, frame.slot_54);
      }
      FUN_002579ec(&frame.slot_54);
    }
    object_ptr = FUN_00257c20(0x18, 4);
    FUN_00257828(object_ptr);
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cdf48);
    thunk_FUN_6c6e_0024ea98(((void *) object_ptr) + 0xc, &frame.slot_50);
    object_ptr->u32_10 = value5;
    object_ptr->u32_14 = 0xffffffff;
    call_ptr = ((void *) value) + 0x38;
    GT_STORE_P(frame.slot_5c , object_ptr);
    FUN_00257ab8(&frame.slot_4c, &frame.slot_5c);
    cursor = FUN_00419288(call_ptr, object2);
    item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_0024f5a4_tmp3, frame.slot_4c);
    if ((((void *) value) + 0x3c) == cursor)
    {
      if (GT_LOAD_P(LocalView_p2r8_b09_00_0024f5a4_tmp3, frame.slot_4c) == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
        aux_ptr = GT_LOAD_P(void, value->voidptr_4c);
      }
      else
      {
        aux_ptr = GT_LOAD_P(void, value->voidptr_4c);
      }
      GT_STORE_P(item_ptr->ptr_14 , aux_ptr);
      item_ptr = FUN_00419250(call_ptr, object2);
      if (((((void *) value) + 0x3c) == item_ptr) || ((*object2) < item_ptr->u32_10))
      {
        FUN_422e_00257ab8(frame.slot_60, gen_arrs32_004f2ed8);
        FUN_6c6e_0026572c(frame.slot_44, object2);
        thunk_FUN_6c6e_0024ea98(frame.slot_40, frame.slot_60);
        item_ptr = FUN_00419530(call_ptr, item_ptr, frame.slot_44);
        FUN_002579ec(frame.slot_40);
        FUN_00265d68(frame.slot_44);
        FUN_002579ec(frame.slot_60);
      }
      if (((void *) (&item_ptr->voidptr_14)) != (&frame.slot_4c))
      {
        FUN_b3b3_00257ad8((void *) (&item_ptr->voidptr_14), GT_LOAD_P(LocalView_p2r8_b09_00_0024f5a4_tmp3, frame.slot_4c));
      }
    }
    else
    {
      temp_ptr = (void *) (cursor + 0x14);
      thunk_FUN_422e_0024ea98(&frame.slot_48, temp_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_0024f5a4_tmp3, frame.slot_4c);
      if (GT_LOAD_P(LocalView_p2r8_b09_00_0024f5a4_tmp3, frame.slot_4c) == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
      }
      if (GT_LOAD_P(LocalView_p2r8_b09_00_NestedView_0024f5a4_1, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
        aux_ptr = 0;
      }
      else
      {
        aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_NestedView_0024f5a4_1, frame.slot_48)->voidptr_14);
      }
      GT_STORE_P(item_ptr->ptr_14 , aux_ptr);
      if (((void *) temp_ptr) != (&frame.slot_4c))
      {
        FUN_b3b3_00257ad8(temp_ptr, GT_LOAD_P(LocalView_p2r8_b09_00_0024f5a4_tmp3, frame.slot_4c));
      }
      FUN_002579ec(&frame.slot_48);
    }
    FUN_002579ec(&frame.slot_4c);
    FUN_002579ec(&frame.slot_50);
  }
  return;
}
