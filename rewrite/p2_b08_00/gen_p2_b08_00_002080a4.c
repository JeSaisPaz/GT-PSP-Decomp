/* GT PSP EBOOT 0x002080a4 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_002080a4(u32 value, u32 value2, Arg2Object_1c1a83 *object3)
{
  s32 state;
  u32 result;
  if ((object3 == 0) || ((state = FUN_73c9_001620e8(object3), state != 0)))
  {
    return 0;
  }
  result = GT_LOAD_FN(Vcall_002080a4_1, GT_LOAD_P(Vtable_002080a4_object3, object3->ptr_0)->ptr_1e0)(object3, value2, value);
  return result;
}
