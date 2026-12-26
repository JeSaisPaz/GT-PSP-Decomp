/* GT PSP EBOOT 0x003770a8 - leaf helper */
#include "g2m_b13.h"
u32 gen_g2m_b13_003770a8(Arg0Object_2fffb9 *value)
{
  u32 result;
  if ((value->u16_c & 9) == 9)
  {
    result = FUN_0037407c(value);
    return result;
  }
  return 0;
}
