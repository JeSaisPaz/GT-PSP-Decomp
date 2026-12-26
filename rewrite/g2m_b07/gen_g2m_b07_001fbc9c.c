/* GT PSP EBOOT 0x001fbc9c - leaf helper */
#include "g2m_b07.h"
u32 gen_g2m_b07_001fbc9c(u8 *object)
{
  Frame_001fbc9c frame;
  FUN_001b15e8(frame.slot_20);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
