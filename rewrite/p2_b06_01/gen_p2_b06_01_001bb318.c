/* GT PSP EBOOT 0x001bb318 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bb318(Arg0Object_cf12cd *value, u32 value2, u32 value3, u32 value4)
{
  LocalView_p2_b06_01_001bb318_ptr *object_ptr;
  u32 result;
  FUN_003304e0(((void *) value) + 0x2b0);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb318_ptr, value->ptr_264);
  result = 0;
  if (object_ptr != 0)
  {
    result = GT_LOAD_FN(Vcall_001bb318_1, GT_LOAD_P(Vtable_001bb318_ptr, object_ptr->ptr_0)->ptr_5c)(object_ptr, value2, value3, value4);
  }
  FUN_0033057c(((void *) value) + 0x2b0);
  return result;
}
