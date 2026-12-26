/* GT PSP EBOOT 0x001f8e88 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f8e88(u8 *object)
{
  Frame_001f8e88 frame;
  FUN_001f8e28(frame.slot_20, gen_arru8_00489af8);
  if (((void *) object) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
