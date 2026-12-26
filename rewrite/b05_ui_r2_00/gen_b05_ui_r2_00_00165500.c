/* GT PSP EBOOT 0x00165500 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00165500(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_00165500 frame;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_00165244(&frame.slot_28, gt_ptr_from_u32(value2));
    FUN_0020bd80(&frame.slot_2c, value4);
    FUN_0020bd80(&frame.slot_30, value4 + 4);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj1, frame.slot_28) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    GT_LOAD_FN(Vcall_00165500_1, GT_LOAD_P(Vtable_00165500_obj1, GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj1, frame.slot_28)->ptr_0)->ptr_1c0)(GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj1, frame.slot_28), 0, frame.slot_2c, GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj2, frame.slot_30));
    FUN_002579ec(&frame.slot_30);
    FUN_002579ec(&frame.slot_2c);
    FUN_002579ec(&frame.slot_28);
  }
  else
    if (value3 == 3)
  {
    FUN_00165244(&frame.slot_30, gt_ptr_from_u32(value2));
    FUN_001a7370(&frame.slot_2c, value4);
    FUN_0020bd80(&frame.slot_28, value4 + 4);
    FUN_0020bd80(&frame.slot_24, value4 + 8);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj2, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    GT_LOAD_FN(Vcall_00165500_2, GT_LOAD_P(Vtable_00165500_obj2, GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj2, frame.slot_30)->ptr_0)->ptr_1c0)(GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj2, frame.slot_30), frame.slot_2c, GT_LOAD_P(LocalView_b05_ui_r2_00_00165500_obj1, frame.slot_28), frame.slot_24);
    FUN_002579ec(&frame.slot_24);
    FUN_002579ec(&frame.slot_28);
    FUN_002579ec(&frame.slot_2c);
    FUN_002579ec(&frame.slot_30);
  }
  return;
}
