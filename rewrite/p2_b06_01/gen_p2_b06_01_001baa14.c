/* GT PSP EBOOT 0x001baa14 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001baa14(Arg0Object_60158d *value, u32 value2)
{
  LocalView_p2_b06_01_001baa14_ptr *object_ptr;
  FUN_003304e0(((void *) value) + 0x2b0);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001baa14_ptr, value->ptr_264);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001baa14_1, GT_LOAD_P(Vtable_001baa14_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr, value2);
  }
  FUN_0033057c(((void *) value) + 0x2b0);
  return;
}
