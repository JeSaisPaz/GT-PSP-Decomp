/* GT PSP EBOOT 0x001bd2f4 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bd2f4(Arg0Object_b35700 *value, void *value2)
{
  LocalView_p2_b06_01_001bd2f4_ptr *object_ptr;
  FUN_003304e0(((void *) value) + 0x2b0);
  FUN_422e_003815e0(((void *) value) + 0x230, value2);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bd2f4_ptr, value->ptr_264);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001bd2f4_1, GT_LOAD_P(Vtable_001bd2f4_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, ((void *) value) + 0x22c);
  }
  FUN_0033057c(((void *) value) + 0x2b0);
  return;
}
