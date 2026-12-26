/* GT PSP EBOOT 0x0016b9dc - leaf helper */
#include "b05_ui_01.h"
u32 fn_str_onactivate_0016b9dc(Arg0Object_533db7 *value, u32 value2, u32 value3)
{
  Frame_0016b9dc frame;
  u8 word;
  u32 result;
  u32 *aux_ptr;
  u32 *temp_ptr;
  Vtable_0016b9dc_tmp *object_ptr;
  if ((value->u32_60 & 4) != 0)
  {
    FUN_00272aa0(&frame.slot_44);
    FUN_00265b3c(frame.slot_48, gen_str_0049eb30);
    FUN_00277fd0(value, &frame.slot_44, frame.slot_48);
    FUN_00265d68(frame.slot_48);
    if (GT_LOAD_P(LocalView_b05_ui_01_0016b9dc_obj2, frame.slot_44) != 0)
    {
      FUN_00272aa0(&frame.slot_40);
      temp_ptr = &frame.slot_3c;
      do
      {
        aux_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        FUN_00272aa0(temp_ptr);
        temp_ptr = aux_ptr;
      }
      while (((void *) (frame.slot_48 + 0x18)) != aux_ptr);
      frame.slot_50 = value2;
      thunk_FUN_6c6e_00272aac(&frame.slot_4c, &frame.slot_50);
      if ((&frame.slot_3c) != (&frame.slot_4c))
      {
        FUN_70d5_00257ad8(&frame.slot_3c, frame.slot_4c);
      }
      FUN_002579ec(&frame.slot_4c);
      frame.slot_58 = value3;
      thunk_FUN_6c6e_00272aac(&frame.slot_54, &frame.slot_58);
      if ((&frame.slot_38) != (&frame.slot_54))
      {
        FUN_70d5_00257ad8(&frame.slot_38, frame.slot_54);
      }
      FUN_002579ec(&frame.slot_54);
      GT_STORE_P(frame.slot_60 , value);
      thunk_FUN_6c6e_00272aac(&frame.slot_5c, &frame.slot_60);
      if ((&frame.slot_34) != (&frame.slot_5c))
      {
        FUN_70d5_00257ad8(&frame.slot_34, frame.slot_5c);
      }
      FUN_002579ec(&frame.slot_5c);
      if (GT_LOAD_P(LocalView_b05_ui_01_0016b9dc_obj2, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_0049e878);
      }
      object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_b05_ui_01_0016b9dc_obj2, frame.slot_44)))[0]);
      GT_LOAD_FN(Vcall_0016b9dc_2, object_ptr->ptr_cc)(GT_LOAD_P(LocalView_b05_ui_01_0016b9dc_obj2, frame.slot_44), &frame.slot_40, 3, &frame.slot_3c);
      if (GT_LOAD_P(LocalView_b05_ui_01_0016b9dc_obj1, frame.slot_40) != 0)
      {
        result = GT_LOAD_FN(Vcall_0016b9dc_1, GT_LOAD_P(Vtable_0016b9dc_obj1, GT_LOAD_P(LocalView_b05_ui_01_0016b9dc_obj1, frame.slot_40)->ptr_0)->ptr_3c)(GT_LOAD_P(LocalView_b05_ui_01_0016b9dc_obj1, frame.slot_40));
        temp_ptr = &frame.slot_34;
        do
        {
          FUN_002579ec(temp_ptr);
          word = temp_ptr != (&frame.slot_3c);
          temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
        }
        while (word);
        FUN_002579ec(&frame.slot_40);
        FUN_002579ec(&frame.slot_44);
        return result;
      }
      temp_ptr = &frame.slot_34;
      do
      {
        FUN_002579ec(temp_ptr);
        word = temp_ptr != (&frame.slot_3c);
        temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
      }
      while (word);
      FUN_002579ec(&frame.slot_40);
    }
    FUN_002579ec(&frame.slot_44);
  }
  return 0;
}
