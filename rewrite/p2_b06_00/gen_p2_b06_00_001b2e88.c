/* GT PSP EBOOT 0x001b2e88 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b2e88(Arg0Object_c03af2 *value, u32 value2)
{
  Frame_001b2e88 frame;
  u8 word;
  s32 data_word;
  u32 *aux_ptr;
  LocalView_p2_b06_00_001b2e88_ptr2 *object_ptr;
  u32 *temp_ptr;
  if (value->s32_134 != 0)
  {
    FUN_00272aa0(frame.slot_34);
    temp_ptr = &frame.slot_30;
    do
    {
      aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
      FUN_00272aa0(temp_ptr);
      temp_ptr = aux_ptr;
    }
    while (frame.slot_28 != aux_ptr);
    frame.slot_3c = value2;
    thunk_FUN_6c6e_00272aac(&frame.slot_38, &frame.slot_3c);
    if ((&frame.slot_30) != (&frame.slot_38))
    {
      FUN_00257ad8(&frame.slot_30, frame.slot_38);
    }
    FUN_002579ec(&frame.slot_38);
    FUN_00281b1c(&frame.slot_40, value->u32_138);
    if ((&frame.slot_2c) != (&frame.slot_40))
    {
      FUN_00257ad8(&frame.slot_2c, frame.slot_40);
    }
    FUN_002579ec(&frame.slot_40);
    object_ptr = GT_LOAD_P(void, value->voidptr_134);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1908);
      data_word = 0;
    }
    else
    {
      (void) data_word;
    }
    GT_LOAD_FN(Vcall_001b2e88_1, GT_LOAD_P(Vtable_001b2e88_ptr2, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_34, 2, &frame.slot_30);
    temp_ptr = &frame.slot_2c;
    do
    {
      FUN_002579ec(temp_ptr);
      word = (&frame.slot_30) != temp_ptr;
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
    }
    while (word);
    FUN_002579ec(frame.slot_34);
  }
  return;
}
