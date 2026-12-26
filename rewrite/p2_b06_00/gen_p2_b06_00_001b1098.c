/* GT PSP EBOOT 0x001b1098 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b1098(Arg0Object_0d51fe *value)
{
  LocalView_p2_b06_00_001b1098_ptr *object_ptr;
  FUN_0020cc54(value);
  for (object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b1098_ptr, value->ptr_84); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b1098_ptr, object_ptr->ptr_54))
  {
    GT_LOAD_FN(Vcall_001b1098_1, GT_LOAD_P(Vtable_001b1098_ptr, object_ptr->ptr_0)->ptr_1b8)(object_ptr);
  }

  return;
}
