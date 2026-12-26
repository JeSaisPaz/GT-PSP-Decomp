/* GT PSP EBOOT 0x00165770 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00165770(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_00165770 frame;
  (void) value;
  (void) value2;
  FUN_00165244(&frame.slot_30, gt_ptr_from_u32(value2));
  if (value3 == 2)
  {
    FUN_1eba_001a7370(&frame.slot_2c, gt_ptr_from_u32(value4));
    FUN_0020bd80(frame.slot_28, value4 + 4);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165770_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    GT_LOAD_FN(Vcall_00165770_1, GT_LOAD_P(Vtable_00165770_obj1, GT_LOAD_P(LocalView_b05_ui_r2_00_00165770_obj1, frame.slot_30)->ptr_0)->ptr_1c4)(GT_LOAD_P(LocalView_b05_ui_r2_00_00165770_obj1, frame.slot_30), frame.slot_2c, frame.slot_28[0]);
    FUN_002579ec(frame.slot_28);
    FUN_002579ec(&frame.slot_2c);
  }
  else
    if (value3 == 1)
  {
    FUN_0020bd80(frame.slot_28, value4);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165770_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    GT_LOAD_FN(Vcall_00165770_1, GT_LOAD_P(Vtable_00165770_obj1, GT_LOAD_P(LocalView_b05_ui_r2_00_00165770_obj1, frame.slot_30)->ptr_0)->ptr_1c4)(GT_LOAD_P(LocalView_b05_ui_r2_00_00165770_obj1, frame.slot_30), 0, frame.slot_28[0]);
    FUN_002579ec(frame.slot_28);
  }
  return FUN_002579ec(&frame.slot_30);
}
