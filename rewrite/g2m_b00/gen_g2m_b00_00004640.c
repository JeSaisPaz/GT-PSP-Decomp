/* GT PSP EBOOT 0x00004640 - leaf helper */
#include "g2m_b00.h"
void *gen_g2m_b00_00004640(void *value, u32 *object2)
{
  Frame_00004640 frame;
  u64 number;
  number = FUN_0012c170(*object2);
  FUN_00259ee8(frame.slot_20, 0, (u32) number, (u32) (number >> 32));
  thunk_FUN_00257a78(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return value;
}
