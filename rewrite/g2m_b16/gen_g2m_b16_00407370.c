/* GT PSP EBOOT 0x00407370 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00407370(u8 *object)
{
  Frame_00407370 frame;
  FUN_001ebbf0(frame.slot_20);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
