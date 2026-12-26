/* GT PSP EBOOT 0x00165438 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00165438(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_00165438 frame;
  (void) value;
  (void) value2;
  if (value3 == 0)
  {
    FUN_00165244(&frame.slot_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165438_obj1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    FUN_1eba_001b4ba0((LocalView_b05_ui_r2_00_00165438_obj1 *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00165438_obj1, frame.slot_20)) + 132));
    FUN_002579ec(&frame.slot_20);
  }
  else
    if (value3 == 1)
  {
    FUN_00165244(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_001a7370(frame.slot_1c, value4);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_00165438_obj1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    GT_LOAD_FN(Vcall_00165438_1, GT_LOAD_P(Vtable_00165438_obj1, GT_LOAD_P(LocalView_b05_ui_r2_00_00165438_obj1, frame.slot_20)->ptr_0)->ptr_1d0)(GT_LOAD_P(LocalView_b05_ui_r2_00_00165438_obj1, frame.slot_20), frame.slot_1c[0]);
    FUN_002579ec(frame.slot_1c);
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
