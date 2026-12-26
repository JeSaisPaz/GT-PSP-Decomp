/* GT PSP EBOOT 0x001b2b6c - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_moptionmenu_001b2b6c(u32 *object, void *object2)
{
  Frame_001b2b6c frame;
  FUN_001b2204(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b2b6c_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a1920);
  }
  FUN_00281b1c(frame.slot_1c, GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b2b6c_1, frame.slot_20)->u32_138);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(&frame.slot_20);
}
