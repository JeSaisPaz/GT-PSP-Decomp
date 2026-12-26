/* GT PSP EBOOT 0x001f19b8 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f19b8(u8 *object)
{
  Frame_001f19b8 frame;
  FUN_001f1948(frame.slot_20, 0, 0);
  if (((void *) object) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
