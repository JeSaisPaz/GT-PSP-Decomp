/* GT PSP EBOOT 0x00423e30 - leaf helper */
#include "p2r3_b16_00.h"
u32 gen_p2r3_b16_00_00423e30(Arg0Object_dd2972 *value)
{
  Frame_00423e30 frame;
  LocalView_p2r3_b16_00_00423e30_ptr *object_ptr;
  void *aux_ptr;
  s32 word;
  FnPtr_00423e30_ptr2 data_word;
  u32 *temp_ptr;
  LocalView_p2r3_b16_00_00423e30_ptr4 *item_ptr;
  LocalView_p2r3_b16_00_NestedView_00423e30_1 *cursor;
  void *scan_ptr;
  FUN_00294c1c(&frame.slot_24, 2);
  cursor = (void *) GT_LOAD_P(LocalView_p2r3_b16_00_00423e30_ptr4, value->ptr_24);
  temp_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r3_b16_00_NestedView_00423e30_1, frame.slot_24)->voidptr_14);
  object_ptr = FUN_00257c20(0x18, 4);
  FUN_00272acc(object_ptr);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004b2b88);
  FUN_6c6e_0026572c(((void *) object_ptr) + 0x14, ((void *) cursor) + 0x10);
  GT_STORE_P(frame.slot_30 , object_ptr);
  thunk_FUN_6c6e_00272ab4(&frame.slot_28, &frame.slot_30);
  if (temp_ptr != (&frame.slot_28))
  {
    FUN_00257ad8(temp_ptr, frame.slot_28);
  }
  FUN_002579ec(&frame.slot_28);
  item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r3_b16_00_00423e30_ptr4, value->ptr_24)->voidptr_14);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ad358);
  }
  scan_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r3_b16_00_NestedView_00423e30_1, frame.slot_24)->voidptr_14);
  data_word = GT_LOAD_FN(FnPtr_00423e30_ptr2, GT_LOAD_P(Vtable_00423e30_ptr4, item_ptr->ptr_0)->ptr_1c);
  FUN_00272aa0(frame.slot_2c);
  (*data_word)(item_ptr, scan_ptr + 4, frame.slot_2c);
  FUN_002579ec(frame.slot_2c);
  if ((((void *) value) + 4) != (&frame.slot_24))
  {
    FUN_b3b3_00257ad8(((void *) value) + 4, GT_LOAD_P(LocalView_p2r3_b16_00_NestedView_00423e30_1, frame.slot_24));
  }
  aux_ptr = thunk_FUN_0035b100(GT_LOAD_P(LocalView_p2r3_b16_00_00423e30_ptr4, value->ptr_24));
  GT_STORE_P(value->ptr_24 , aux_ptr);
  return FUN_002579ec(&frame.slot_24);
}
