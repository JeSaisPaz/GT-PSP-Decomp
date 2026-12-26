/* GT PSP EBOOT 0x001e8798 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e8798(Arg0Object_5b0c6b *value)
{
  LocalView_b07_proj_r2_02_001e8798_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e8798_ptr, value->ptr_10);
  if (object_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_001e8798_1, GT_LOAD_P(Vtable_001e8798_ptr, object_ptr->ptr_0)->ptr_11c)(object_ptr);
  return;
}
