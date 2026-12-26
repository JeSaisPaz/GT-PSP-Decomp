/* GT PSP EBOOT 0x001e5504 - leaf helper */
#include "g2m_b07.h"
u32 gen_g2m_b07_001e5504(u8 *object)
{
  Frame_001e5504 frame;
  FUN_001e4c54(frame.slot_20);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
