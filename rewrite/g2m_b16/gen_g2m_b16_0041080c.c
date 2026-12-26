/* GT PSP EBOOT 0x0041080c - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_0041080c(Arg0Object_533db7 *value)
{
  return (value->u32_60 & 0x3ffff) >> 0x11;
}
