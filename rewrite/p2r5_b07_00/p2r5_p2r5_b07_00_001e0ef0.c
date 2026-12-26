/* GT PSP EBOOT 0x001e0ef0 - leaf helper */
#include "p2r5_b07_00.h"
u32 p2r5_p2r5_b07_00_001e0ef0(Arg0Object_7b258e *value, u32 value2, Arg2Object_9d575c *object3)
{
  void *aux_ptr;
  (void) value2;
  fn_str_onfocusenter_0016c06c(value, value2, object3);
  aux_ptr = (void *) GT_LOAD_FN(Vcall_001e0ef0_1, GT_LOAD_P(Vtable_001e0ef0_object3, object3->ptr_0)->ptr_118)(object3);
  if (value == aux_ptr)
  {
    value->u32_1d8 = 1;
  }
  return 1;
}
