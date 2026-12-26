/* GT PSP EBOOT 0x001ac284 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001ac284(Arg0Object_8a5ee1 *value, s32 value2)
{
  FUN_003304e0(gen_arru8_004f0acc);
  if (value2 != 0)
  {
    FUN_00257a08(value2);
  }
  if (value->s32_54 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, value->voidptr_54));
  }
  value->s32_54 = value2;
  FUN_0033057c(gen_arru8_004f0acc);
  return;
}
