/* GT PSP EBOOT 0x00410818 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00410818(Arg0Object_533db7 *value, u32 value2)
{
  value->u32_60 = (value->u32_60 & 0xfffdffff) | ((value2 & 1) << 0x11);
  return;
}
