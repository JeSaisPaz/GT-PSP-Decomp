/* GT PSP EBOOT 0x001d149c - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d149c(u32 value, u32 value2, Arg2Object_36294e *object3)
{
  s32 state;
  u32 result;
  if ((object3 == 0) || ((state = FUN_73c9_001620e8(object3), state != 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(Vcall_001d149c_1, GT_LOAD_P(Vtable_001d149c_object3, object3->ptr_0)->ptr_1d4)(object3, value2, value);
  return result;
}
