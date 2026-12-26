/* GT PSP EBOOT 0x0020dc60 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020dc60(u8 *object)
{
  Frame_0020dc60 frame;
  FUN_0020dbf0(frame.slot_20, 0, 0);
  if (((void *) object) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
