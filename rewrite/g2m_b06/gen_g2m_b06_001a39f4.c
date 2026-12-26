/* GT PSP EBOOT 0x001a39f4 - leaf helper */
#include "g2m_b06.h"
u32 gen_g2m_b06_001a39f4(u8 *object)
{
  Frame_001a39f4 frame;
  FUN_001a3644(frame.slot_20, 0);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
