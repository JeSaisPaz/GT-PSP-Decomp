/* GT PSP EBOOT 0x001f9c8c - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f9c8c(u32 *object, void *object2)
{
  Frame_001f9c8c frame;
  FUN_001f9b7c(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f9c8c_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a4818);
  }
  FUN_00281b1c(frame.slot_1c, GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f9c8c_1, frame.slot_20)->u32_14);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(&frame.slot_20);
}
