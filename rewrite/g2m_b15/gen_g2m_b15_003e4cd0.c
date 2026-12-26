/* GT PSP EBOOT 0x003e4cd0 - leaf helper */
#include "g2m_b15.h"
u32 gen_g2m_b15_003e4cd0(Arg0Object_d4ae63 *value)
{
  return (value->u32_e0 & 0x7ffff) >> 0x12;
}
