/* GT PSP EBOOT 0x00200254 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00200254(u8 *object)
{
  Frame_00200254 frame;
  FUN_00200204(frame.slot_20);
  if (((void *) object) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
