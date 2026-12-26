/* GT PSP EBOOT 0x003e4c74 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003e4c74(Arg0Object_d4ae63 *value, u32 value2)
{
  value->u32_e0 = (value->u32_e0 & 0xffffdfff) | ((value2 & 1) << 0xd);
  return;
}
