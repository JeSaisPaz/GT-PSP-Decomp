/* GT PSP EBOOT 0x00087960 - leaf helper */
#include "g2m_b02.h"
void gen_g2m_b02_00087960(Arg0Object_1d716d *value)
{
  if (value->s32_1c == 2)
  {
    FUN_0008e988(GT_LOAD_P(s32, value->ptr_14));
    return;
  }
  return;
}
