/* GT PSP EBOOT 0x00372080 - leaf helper */
#include "g2m_b13.h"
u32 gen_g2m_b13_00372080(u32 value, Arg1Object_1db263 *value2, Arg1Object_1db263 *value3)
{
  u32 word;
  (void) value;
  word = 1;
  if ((value2->u32_8 <= value3->u32_8) && ((word = 0xffffffff, value3->u32_8 <= value2->u32_8)))
  {
    word = 0;
  }
  return word;
}
