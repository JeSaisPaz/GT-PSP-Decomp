/* GT PSP EBOOT 0x001f9fc4 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f9fc4(u32 value, u32 value2, Arg2Object_ce3158 *object3)
{
  u32 result;
  if (object3 == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(Vcall_001f9fc4_1, GT_LOAD_P(Vtable_001f9fc4_object3, object3->ptr_0)->ptr_1e4)(object3, value2, value);
  return result;
}
