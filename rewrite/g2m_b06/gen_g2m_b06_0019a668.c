/* GT PSP EBOOT 0x0019a668 - leaf helper */
#include "g2m_b06.h"
u32 gen_g2m_b06_0019a668(u8 *object)
{
  Frame_0019a668 frame;
  FUN_0019a024(frame.slot_20);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
