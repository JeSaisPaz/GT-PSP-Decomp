/* GT PSP EBOOT 0x004107f8 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_004107f8(Arg0Object_533db7 *value, u32 value2)
{
  value->u32_60 = (value->u32_60 & 0xfffeffff) | ((value2 & 1) << 0x10);
  return;
}
