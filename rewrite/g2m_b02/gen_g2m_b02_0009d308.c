/* GT PSP EBOOT 0x0009d308 - leaf helper */
#include "g2m_b02.h"
void gen_g2m_b02_0009d308(u32 value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  (void) value;
  if (value2 == '\0')
  {
    FUN_000a73bc();
    return;
  }
  FUN_000a73d0();
  return;
}
