/* GT PSP EBOOT 0x001ac8e4 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001ac8e4(Arg0Object_4890e2 *value, s32 value2)
{
  FUN_003304e0(gen_arru8_004f0acc);
  if (value2 != 0)
  {
    FUN_00257a08(value2);
  }
  if (value->s32_48 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, value->voidptr_48));
  }
  value->s32_48 = value2;
  return FUN_0033057c(gen_arru8_004f0acc);
}
