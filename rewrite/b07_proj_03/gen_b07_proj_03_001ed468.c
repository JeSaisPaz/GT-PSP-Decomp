/* GT PSP EBOOT 0x001ed468 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001ed468(u32 *object)
{
  Frame_001ed468 frame;
  FUN_00272aa0(frame.slot_20);
  FUN_001ed3e8(frame.slot_1c, frame.slot_20, 0, 0);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(frame.slot_20);
}
