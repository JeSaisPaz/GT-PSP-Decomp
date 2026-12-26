/* GT PSP EBOOT 0x00165658 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00165658(u32 value, u32 value2, s32 value3, s32 value4)
{
  Frame_00165658 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_00165244(&frame.slot_1c, gt_ptr_from_u32(value2));
    FUN_0020bd80(&frame.slot_20, value4);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    GT_LOAD_FN(Vcall_00165658_1, GT_LOAD_P(Vtable_00165658_obj1, GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj1, frame.slot_1c)->ptr_0)->ptr_1c8)(GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj1, frame.slot_1c), 0, GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj2, frame.slot_20));
    FUN_002579ec(&frame.slot_20);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 2)
  {
    FUN_00165244(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_001a7370(&frame.slot_1c, value4);
    FUN_0020bd80(frame.slot_18, value4 + 4);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    GT_LOAD_FN(Vcall_00165658_2, GT_LOAD_P(Vtable_00165658_obj2, GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj2, frame.slot_20)->ptr_0)->ptr_1c8)(GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj2, frame.slot_20), GT_LOAD_P(LocalView_b05_ui_r2_00_00165658_obj1, frame.slot_1c), frame.slot_18[0]);
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
