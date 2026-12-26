/* GT PSP EBOOT 0x001d0ce4 - leaf helper */
#include "b07_proj_r2_01.h"
u32 gen_b07_proj_r2_01_001d0ce4(u32 value, u32 value2, Arg2Object_666d70 *object3)
{
  u32 result;
  if (object3 == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(Vcall_001d0ce4_1, GT_LOAD_P(Vtable_001d0ce4_object3, object3->ptr_0)->ptr_1e8)(object3, value2, value);
  return result;
}
