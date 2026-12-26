/* GT PSP EBOOT 0x0033cb7c - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033cb7c(Arg0Object_54ab78 *value, u32 value2, u32 value3, u32 value4, s32 value5)
{
  (void) value2;
  (void) value3;
  if ((GT_LOAD_FN(Vcall_0033cb7c_1, value->ptr_98c) == 0) || (value5 != 0x348))
  {
    return;
  }
  GT_LOAD_FN(Vcall_0033cb7c_1, value->ptr_98c)(value4, value->u32_988, value3, value4, value5);
  return;
}
