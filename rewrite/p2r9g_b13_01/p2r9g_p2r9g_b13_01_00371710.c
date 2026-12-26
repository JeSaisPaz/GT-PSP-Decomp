/* GT PSP EBOOT 0x00371710 - leaf helper */
#include "p2r9g_b13_01.h"
void p2r9g_p2r9g_b13_01_00371710(void *value, u32 value2, u32 value3, u32 value4)
{
  Frame_00371710 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  u32 word;
  u32 data_word;
  s32 state;
  u32 field_value;
  LocalView_p2r9g_b13_01_00371710_ptr2 *object_ptr;
  u32 *call_ptr;
  LocalView_p2r9g_b13_01_00371710_ptr4 *item_ptr;
  u8 raw_word;
  GT_STORE_P(frame.slot_80 , (void *) value);
  frame.slot_70 = (s32) ((__INTPTR_TYPE__) value);
  frame.slot_6c = value2;
  frame.slot_68 = value3;
  frame.slot_64 = value4;
  FUN_0037070c(frame.slot_a50, &raw_word, gt_u32_from_ptr(__builtin_return_address(0)));
  call_ptr = (void *) frame.slot_a50;
  aux_ptr = (u32 *) (((u8 *) frame.slot_a50) + 1256);
  do
  {
    item_ptr = (void *) aux_ptr;
    object_ptr = (void *) call_ptr;
    word = object_ptr->u32_4;
    data_word = object_ptr->u32_8;
    field_value = object_ptr->u32_c;
    item_ptr->u32_0 = object_ptr->u32_0;
    call_ptr = ((void *) object_ptr) + 0x10;
    item_ptr->u32_4 = word;
    item_ptr->u32_8 = data_word;
    item_ptr->u32_c = field_value;
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_00371710_1, frame.slot_80);
    aux_ptr = &item_ptr->u32_10;
  }
  while (call_ptr != ((u32 *) (((u8 *) frame.slot_a50) + 1248)));
  word = *call_ptr;
  state = GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_00371710_1, frame.slot_80)->s32_c;
  item_ptr->u32_14 = object_ptr->u32_14;
  item_ptr->u32_10 = word;
  if (state == 0)
  {
    temp_ptr = (void *) FUN_0037164c(temp_ptr, (u32 *) (((u8 *) frame.slot_a50) + 1256));
  }
  else
  {
    temp_ptr = (void *) FUN_003713bc(GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_00371710_1, frame.slot_80), (u32 *) (((u8 *) frame.slot_a50) + 1256));
  }
  if (temp_ptr != ((void *) ((__INTPTR_TYPE__) 7)))
  {
    FUN_00373b04();
  }
  FUN_0036fd9c(frame.slot_a50, (u32 *) (((u8 *) frame.slot_a50) + 1256));
  return;
}
