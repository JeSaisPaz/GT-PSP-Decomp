/* GT PSP EBOOT 0x0017a884 - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mtooltipface_0017a884(u32 value1, void *object2)
{
  (void) value1;
  Frame_0017a884 frame;
  FUN_0017a844(frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017a884_1, frame.slot_20[0]) == 0)
  {
    FUN_00257b7c(gen_str_0049f400);
  }
  GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017a884_1, frame.slot_20[0])->u32_1ac = GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017a884_1, frame.slot_20[0])->u32_130;
  GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017a884_1, frame.slot_20[0])->u32_1b0 = GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017a884_1, frame.slot_20[0])->u32_134;
  return FUN_002579ec(frame.slot_20);
}
