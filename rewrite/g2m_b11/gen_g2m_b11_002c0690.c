/* GT PSP EBOOT 0x002c0690 - leaf helper */
#include "g2m_b11.h"
u32 gen_g2m_b11_002c0690(u32 value, void *value2)
{
  s32 state;
  (void) value;
  state = FUN_003778c4(value2, gen_arru8_004b0708);
  return (u8) (state == 0);
}
