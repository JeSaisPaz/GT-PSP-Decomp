/* GT PSP EBOOT 0x00169cd4 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00169cd4(u8 *object, void *object2)
{
  Frame_00169cd4 frame;
  FUN_00165244(frame.slot_1c, object2);
  if (GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00169cd4_1, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_0049e880);
  }
  FUN_00281b1c(&frame.slot_20, GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00169cd4_1, frame.slot_1c[0])->u32_8c);
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_70d5_00257ad8(object, frame.slot_20);
  }
  FUN_002579ec(&frame.slot_20);
  return FUN_002579ec(frame.slot_1c);
}
