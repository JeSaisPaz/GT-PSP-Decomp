/* GT PSP EBOOT 0x002849a0 - leaf helper */
#include "g2m_b10.h"
u32 gen_g2m_b10_002849a0(u8 *object)
{
  Frame_002849a0 frame;
  FUN_00283eec(frame.slot_20, 0.0f);
  if (((void *) object) != frame.slot_20)
  {
    FUN_00257ad8(object, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
