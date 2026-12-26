/* GT PSP EBOOT 0x0036f3f0 - leaf helper */
#include "p2_b13_01.h"
void gen_p2_b13_01_0036f3f0(Arg0Object_3999e0 *value)
{
  if (GT_LOAD_FN(Vcall_0036f3f0_1, value->ptr_8) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0036f3f0_1, value->ptr_8)(1, value);
  return;
}
