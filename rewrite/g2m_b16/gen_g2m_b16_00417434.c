/* GT PSP EBOOT 0x00417434 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00417434(u8 *object)
{
  Frame_00417434 frame;
  FUN_00233e90(frame.slot_20);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
