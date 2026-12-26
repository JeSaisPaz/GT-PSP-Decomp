/* GT PSP EBOOT 0x001c288c - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mproject_001c288c(Arg0Object_382c4a *value)
{
  Frame_001c288c frame;
  u32 result;
  LocalView_b07_proj_r2_00_001c288c_ptr *object_ptr;
  LocalView_b07_proj_r2_00_001c288c_ptr2 *item_ptr;
  s32 state;
  FnPtr_001c288c_ptr3 word;
  item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c288c_ptr2, value->ptr_38);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a23d4);
  }
  GT_LOAD_FN(Vcall_001c288c_1, GT_LOAD_P(Vtable_001c288c_ptr2, item_ptr->ptr_0)->ptr_12c)(item_ptr);
  state = value->s32_3c;
  frame.slot_34 = 0;
  frame.slot_44 = 0;
  frame.slot_40 = 0;
  GT_STORE_P(frame.slot_3c , (void *) (&frame.slot_44));
  GT_STORE_P(frame.slot_38 , &frame.slot_44);
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a2384);
  }
  FUN_002791f8(state, frame.slot_48);
  if (((void *) GT_LOAD_P(LocalView_b07_proj_r2_00_001c288c_ptr, frame.slot_3c)) != (&frame.slot_44))
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c288c_ptr, frame.slot_3c);
    do
    {
      FUN_1eba_001b0108(&frame.slot_4c);
      item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c288c_ptr2, object_ptr->ptr_14);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a23cc);
      }
      word = GT_LOAD_FN(FnPtr_001c288c_ptr3, GT_LOAD_P(Vtable_001c288c_ptr2, item_ptr->ptr_0)->ptr_1c);
      FUN_00272aa0(frame.slot_50);
      (*word)(item_ptr, &frame.slot_4c, frame.slot_50);
      FUN_002579ec(frame.slot_50);
      item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c288c_ptr2, frame.slot_4c);
      if (GT_LOAD_P(LocalView_b07_proj_r2_00_001c288c_ptr2, frame.slot_4c) == 0)
      {
        FUN_00257b7c(gen_str_004a2378);
      }
      (void) state;
      result = FUN_73c9_001c0fd4(value);
      GT_LOAD_FN(Vcall_001c288c_2, GT_LOAD_P(Vtable_001c288c_ptr2, item_ptr->ptr_0)->ptr_158)(item_ptr, result);
      object_ptr = FUN_91c7_0035b100(object_ptr);
      FUN_002579ec(&frame.slot_4c);
    }
    while (((void *) (&frame.slot_44)) != object_ptr);
  }
  FUN_003fc860(frame.slot_48, frame.slot_40);
  return;
}
