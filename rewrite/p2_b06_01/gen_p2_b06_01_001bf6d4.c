/* GT PSP EBOOT 0x001bf6d4 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bf6d4(u32 value, u32 value2, Arg2Object_0b295c *object3)
{
  s32 state;
  u32 result;
  if ((object3 == 0) || ((state = FUN_73c9_001620e8(object3), state != 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(Vcall_001bf6d4_1, GT_LOAD_P(Vtable_001bf6d4_object3, object3->ptr_0)->ptr_1ec)(object3, value2, value);
  return result;
}
