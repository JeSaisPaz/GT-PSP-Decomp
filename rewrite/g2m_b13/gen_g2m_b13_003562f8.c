/* GT PSP EBOOT 0x003562f8 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_003562f8(u32 value, Arg1Object_059865 *value2, u32 value3)
{
  if (GT_LOAD_FN(Vcall_003562f8_1, value2->ptr_12e0) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_003562f8_1, value2->ptr_12e0)(value, value3, value3);
  return;
}
