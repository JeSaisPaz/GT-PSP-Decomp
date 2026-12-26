/* GT PSP EBOOT 0x003e4c48 - leaf helper */
#include "g2m_b15.h"
u32 gen_g2m_b15_003e4c48(Arg0Object_d4ae63 *value)
{
  return (value->u32_e0 & 0x1fff) >> 0xc;
}
