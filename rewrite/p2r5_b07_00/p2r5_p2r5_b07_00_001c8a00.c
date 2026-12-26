/* GT PSP EBOOT 0x001c8a00 - leaf helper */
#include "p2r5_b07_00.h"
u32 p2r5_p2r5_b07_00_001c8a00(Arg0Object_12c315 *value, u32 value2, Arg2Object_574ac0 *object3)
{
  void *aux_ptr;
  (void) value2;
  fn_str_onfocusenter_0016c06c(value, value2, object3);
  aux_ptr = (void *) GT_LOAD_FN(Vcall_001c8a00_1, GT_LOAD_P(Vtable_001c8a00_object3, object3->ptr_0)->ptr_118)(object3);
  if (value == aux_ptr)
  {
    value->u32_1c0 = 1;
  }
  return 1;
}
