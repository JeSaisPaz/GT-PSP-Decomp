/* GT PSP EBOOT 0x0016c630 - leaf helper */
#include "b05_ui_01.h"
void fn_str_onclosekeyboard_0016c630(Arg0Object_533db7 *value, u32 value2)
{
  Frame_0016c630 frame;
  if ((value->u32_60 & 4) != 0)
  {
    FUN_00272aa0(&frame.slot_34);
    FUN_00265b3c(frame.slot_38, gen_str_0049eb84);
    FUN_00277fd0(value, &frame.slot_34, frame.slot_38);
    FUN_00265d68(frame.slot_38);
    if (GT_LOAD_P(LocalView_b05_ui_01_0016c630_obj1, frame.slot_34) != 0)
    {
      FUN_00272aa0(frame.slot_30);
      FUN_00272aa0(frame.slot_2c);
      frame.slot_40 = value2;
      thunk_FUN_6c6e_00272aac(&frame.slot_3c, &frame.slot_40);
      if (frame.slot_2c != (&frame.slot_3c))
      {
        FUN_70d5_00257ad8(frame.slot_2c, frame.slot_3c);
      }
      FUN_002579ec(&frame.slot_3c);
      if (GT_LOAD_P(LocalView_b05_ui_01_0016c630_obj1, frame.slot_34) == 0)
      {
        FUN_00257b7c(gen_str_0049e878);
      }
      GT_LOAD_FN(Vcall_0016c630_1, GT_LOAD_P(Vtable_0016c630_obj1, GT_LOAD_P(LocalView_b05_ui_01_0016c630_obj1, frame.slot_34)->ptr_0)->ptr_cc)(GT_LOAD_P(LocalView_b05_ui_01_0016c630_obj1, frame.slot_34), frame.slot_30, 1, frame.slot_2c);
      FUN_002579ec(frame.slot_2c);
      FUN_002579ec(frame.slot_30);
    }
    FUN_002579ec(&frame.slot_34);
  }
  return;
}
