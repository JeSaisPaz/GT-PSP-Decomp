/* GT PSP EBOOT 0x001fc4f8 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fc4f8(float value, float value2, Arg2Object_d520c0 *value3)
{
  LocalView_b07_proj_04_001fc4f8_ptr *object_ptr;
  for (object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fc4f8_ptr, value3->ptr_f4); object_ptr != 0; object_ptr = FUN_00164a38(object_ptr))
  {
    GT_LOAD_FN(Vcall_001fc4f8_1, GT_LOAD_P(Vtable_001fc4f8_ptr, object_ptr->ptr_0)->ptr_22c)(value, value2, object_ptr);
  }

  FUN_00166bf4(value, value2, value3);
  return;
}
