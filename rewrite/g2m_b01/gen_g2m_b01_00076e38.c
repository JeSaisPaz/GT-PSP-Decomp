/* GT PSP EBOOT 0x00076e38 - leaf helper */
#include "g2m_b01.h"
u32 gen_g2m_b01_00076e38(Arg0Object_5f5451 *value, u32 value2)
{
  u32 result;
  if (value2 < 0x18)
  {
    result = FUN_00076de4(value->u32_4, value2);
    return result;
  }
  return 0;
}
