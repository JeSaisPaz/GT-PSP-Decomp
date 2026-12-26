/* GT PSP EBOOT 0x001f200c - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f200c(u8 *object)
{
  Frame_001f200c frame;
  FUN_001f1f9c(frame.slot_20, 0, 0);
  if (((void *) object) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
