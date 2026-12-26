/* GT PSP EBOOT 0x0033ad24 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033ad24(Arg0Object_d26b60 *value, u32 value2, u32 value3)
{
  if (GT_LOAD_FN(Vcall_0033ad24_1, value->ptr_10) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0033ad24_1, value->ptr_10)(value2, value3, value->u32_14);
  return;
}
