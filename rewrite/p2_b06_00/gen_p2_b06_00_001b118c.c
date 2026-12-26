/* GT PSP EBOOT 0x001b118c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b118c(Arg0Object_7aa529 *value)
{
  LocalView_p2_b06_00_001b118c_ptr *object_ptr;
  FUN_0020ca3c(value);
  for (object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b118c_ptr, value->ptr_84); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b118c_ptr, object_ptr->ptr_54))
  {
    GT_LOAD_FN(Vcall_001b118c_1, GT_LOAD_P(Vtable_001b118c_ptr, object_ptr->ptr_0)->ptr_1b0)(object_ptr);
  }

  return;
}
