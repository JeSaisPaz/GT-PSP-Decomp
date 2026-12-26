/* GT PSP EBOOT 0x00021808 - leaf helper */
#include "g2m_b00.h"
u32 gen_g2m_b00_00021808(u8 *object)
{
  Frame_00021808 frame;
  FUN_00020fc0(frame.slot_20);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
