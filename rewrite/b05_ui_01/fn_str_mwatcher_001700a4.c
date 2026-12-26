/* GT PSP EBOOT 0x001700a4 - leaf helper */
#include "b05_ui_01.h"
u32 fn_str_mwatcher_001700a4(u8 *object, void *object2)
{
  Frame_001700a4 frame;
  FUN_0016fef8(frame.slot_1c, object2);
  if (GT_LOAD_P(LocalView_b05_ui_01_NestedView_001700a4_1, frame.slot_1c[0]) == 0)
  {
    FUN_00257b7c(gen_str_0049ebf0);
  }
  FUN_00281b1c(&frame.slot_20, GT_LOAD_P(LocalView_b05_ui_01_NestedView_001700a4_1, frame.slot_1c[0])->u32_18);
  if (((void *) object) != (&frame.slot_20))
  {
    FUN_70d5_00257ad8(object, frame.slot_20);
  }
  FUN_002579ec(&frame.slot_20);
  return FUN_002579ec(frame.slot_1c);
}
