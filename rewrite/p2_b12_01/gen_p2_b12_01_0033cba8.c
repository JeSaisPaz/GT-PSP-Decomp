/* GT PSP EBOOT 0x0033cba8 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033cba8(Arg0Object_341a4a *value, u32 value2, u32 value3, Arg3Object_a93c28 *value4, u32 value5)
{
  (void) value2;
  (void) value3;
  if (3 < value5)
  {
    if (GT_LOAD_FN(Vcall_0033cba8_1, value->ptr_24) != 0)
    {
      GT_LOAD_FN(Vcall_0033cba8_1, value->ptr_24)(value4->u32_c, value4->u16_10, ((void *) value4) + 0x14, value4->u16_12, value->u32_28);
      return;
    }
  }
  return;
}
