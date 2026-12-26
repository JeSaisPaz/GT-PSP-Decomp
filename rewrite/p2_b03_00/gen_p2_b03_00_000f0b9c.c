/* GT PSP EBOOT 0x000f0b9c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f0b9c(Arg0Object_63b0e9 *object)
{
  LocalView_p2_b03_00_000f0b9c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, object->voidptr_4);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_000f0b9c_1, GT_LOAD_P(Vtable_000f0b9c_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_0);
    object->u32_0 = 0;
    object->u32_4 = 0;
  }
  return;
}
