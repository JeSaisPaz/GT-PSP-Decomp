/* GT PSP EBOOT 0x001bb228 - leaf helper */
#include "p2_b06_01.h"
u64 gen_p2_b06_01_001bb228(Arg0Object_96da9b *value)
{
  LocalView_p2_b06_01_001bb228_ptr *object_ptr;
  u64 result;
  FUN_003304e0(((void *) value) + 0x2b0);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb228_ptr, value->ptr_264);
  result = 0;
  if (object_ptr != 0)
  {
    result = GT_LOAD_FN(Vcall_001bb228_1, GT_LOAD_P(Vtable_001bb228_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
  }
  FUN_0033057c(((void *) value) + 0x2b0);
  return result;
}
