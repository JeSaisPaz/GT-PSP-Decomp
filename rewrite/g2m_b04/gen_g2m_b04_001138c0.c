/* GT PSP EBOOT 0x001138c0 - leaf helper */
#include "g2m_b04.h"
void gen_g2m_b04_001138c0(Arg0Object_eb104c *value, u32 value2, u32 value3)
{
  value->u32_4 = value2;
  FUN_00123304(value->u32_8, value2, value3);
  return;
}
