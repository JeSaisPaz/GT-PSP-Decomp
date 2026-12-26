/* GT PSP EBOOT 0x001bb5d0 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bb5d0(float value_float, Arg1Object_873143 *value2)
{
  LocalView_p2_b06_01_001bb5d0_ptr *object_ptr;
  FUN_003304e0(((void *) value2) + 0x2b0);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb5d0_ptr, value2->ptr_264);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001bb5d0_1, GT_LOAD_P(Vtable_001bb5d0_ptr, object_ptr->ptr_0)->ptr_70)(value_float, object_ptr);
  }
  FUN_0033057c(((void *) value2) + 0x2b0);
  return;
}
