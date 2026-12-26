/* GT PSP EBOOT 0x001d2070 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mkeyevent_001d2070(u32 *object, void *object2)
{
  Frame_001d2070 frame;
  FUN_001d1df4(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d2070_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a2e2c);
  }
  FUN_00281b1c(frame.slot_1c, GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d2070_1, frame.slot_20)->u32_2c & 0xf);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(&frame.slot_20);
}
