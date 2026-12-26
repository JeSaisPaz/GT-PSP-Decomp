/* GT PSP EBOOT 0x003e4cbc - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003e4cbc(Arg0Object_d4ae63 *value, u32 value2)
{
  value->u32_e0 = (value->u32_e0 & 0xfffdffff) | ((value2 & 1) << 0x11);
  return;
}
