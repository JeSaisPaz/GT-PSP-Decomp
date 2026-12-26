/* GT PSP EBOOT 0x0020c820 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020c820(Arg0Object_35e514 *value, u32 value2)
{
  Frame_0020c820 frame;
  u8 word;
  s32 data_word;
  u32 *aux_ptr;
  LocalView_p2_b08_00_0020c820_ptr2 *object_ptr;
  u32 *temp_ptr;
  FUN_003304e0(gen_arru8_004f21b0);
  if (value->s32_6c != 0)
  {
    temp_ptr = &frame.slot_30;
    do
    {
      aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
      FUN_00272aa0(temp_ptr);
      temp_ptr = aux_ptr;
    }
    while (aux_ptr != frame.slot_28);
    frame.slot_3c = value2;
    thunk_FUN_6c6e_00272aac(&frame.slot_38, &frame.slot_3c);
    if ((&frame.slot_30) != (&frame.slot_38))
    {
      FUN_00257ad8(&frame.slot_30, frame.slot_38);
    }
    FUN_002579ec(&frame.slot_38);
    GT_STORE_P(frame.slot_44 , value);
    thunk_FUN_6c6e_00272aac(&frame.slot_40, &frame.slot_44);
    if ((&frame.slot_2c) != (&frame.slot_40))
    {
      FUN_00257ad8(&frame.slot_2c, frame.slot_40);
    }
    FUN_002579ec(&frame.slot_40);
    FUN_00272aa0(&frame.slot_34);
    object_ptr = GT_LOAD_P(void, value->voidptr_6c);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5714);
      data_word = 0;
    }
    else
    {
      (void) data_word;
    }
    GT_LOAD_FN(Vcall_0020c820_1, GT_LOAD_P(Vtable_0020c820_ptr2, object_ptr->ptr_0)->ptr_cc)(object_ptr, &frame.slot_34, 2, &frame.slot_30);
    FUN_002579ec(&frame.slot_34);
    temp_ptr = &frame.slot_2c;
    do
    {
      FUN_002579ec(temp_ptr);
      word = temp_ptr != (&frame.slot_30);
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
    }
    while (word);
  }
  if (value->s32_64 != 0)
  {
    FUN_00294c1c(&frame.slot_34, 1);
    temp_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b08_00_NestedView_0020c820_1, frame.slot_34)->voidptr_14);
    GT_STORE_P(frame.slot_4c , value);
    thunk_FUN_6c6e_00272aac(&frame.slot_48, &frame.slot_4c);
    if (temp_ptr != (&frame.slot_48))
    {
      FUN_00257ad8(temp_ptr, frame.slot_48);
    }
    FUN_002579ec(&frame.slot_48);
    FUN_0019897c(frame.slot_50, value2, value, &value->s32_64, &frame.slot_34);
    FUN_001a5324(gt_ptr_from_u32(value2), frame.slot_50);
    FUN_002579ec(frame.slot_50);
    FUN_002579ec(&frame.slot_34);
  }
  return FUN_0033057c(gen_arru8_004f21b0);
}
