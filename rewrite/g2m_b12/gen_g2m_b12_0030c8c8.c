/* GT PSP EBOOT 0x0030c8c8 - leaf helper */
#include "g2m_b12.h"
void gen_g2m_b12_0030c8c8(u32 value, Arg1Object_999af4 *value2)
{
  (void) value;
  if (value2->s32_54 == 0)
  {
    value2->u32_a8 = 2;
    return;
  }
  FUN_003083dc(value2->s32_54, value2);
  return;
}
