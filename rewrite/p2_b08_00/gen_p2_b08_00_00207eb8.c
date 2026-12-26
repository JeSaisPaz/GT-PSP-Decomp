/* GT PSP EBOOT 0x00207eb8 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00207eb8(u8 *object)
{
  Frame_00207eb8 frame;
  FUN_2d65_00207e48(frame.slot_20, 0, 0);
  if (((void *) object) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
