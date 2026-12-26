/* GT PSP EBOOT 0x001f1480 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001f1480(u32 value, u32 value2, Arg2Object_228fa3 *object3)
{
  u32 result;
  if (object3 == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(Vcall_001f1480_1, GT_LOAD_P(Vtable_001f1480_object3, object3->ptr_0)->ptr_200)(object3, value2, value);
  return result;
}
