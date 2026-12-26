/* GT PSP EBOOT 0x0033ad00 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033ad00(Arg0Object_81e374 *value, u32 value2, u32 value3)
{
  if (GT_LOAD_FN(Vcall_0033ad00_1, value->ptr_c) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0033ad00_1, value->ptr_c)(value2, value3, value->u32_14);
  return;
}
