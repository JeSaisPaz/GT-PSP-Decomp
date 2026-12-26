/* GT PSP EBOOT 0x003278ec - leaf helper */
#include "g2m_b12.h"
u32 gen_g2m_b12_003278ec(Arg1Object_5f5451 *value, Arg1Object_5f5451 *value2)
{
  u32 word;
  word = 0xffffffff;
  if (value2->u32_4 <= value->u32_4)
  {
    word = (u32) (value2->u32_4 < value->u32_4);
  }
  return word;
}
