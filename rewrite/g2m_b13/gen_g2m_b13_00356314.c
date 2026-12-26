/* GT PSP EBOOT 0x00356314 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_00356314(u32 value, Arg1Object_7ad671 *value2, u32 value3)
{
  if (GT_LOAD_FN(Vcall_00356314_1, value2->ptr_12e4) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_00356314_1, value2->ptr_12e4)(value, value3, value3);
  return;
}
