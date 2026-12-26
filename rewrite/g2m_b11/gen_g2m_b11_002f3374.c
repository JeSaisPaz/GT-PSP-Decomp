/* GT PSP EBOOT 0x002f3374 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002f3374(Arg0Object_249bf1 *value, s8 value2)
{
  if (value2 == '\0')
  {
    value->u8_8 = value->u8_8 & 0xdf;
    return;
  }
  value->u8_8 = value->u8_8 | 0x20;
  return;
}
