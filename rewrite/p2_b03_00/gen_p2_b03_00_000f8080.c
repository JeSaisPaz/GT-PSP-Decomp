/* GT PSP EBOOT 0x000f8080 - leaf helper */
#include "p2_b03_00.h"
u32 gen_p2_b03_00_000f8080(Arg0Object_039b10 *object)
{
  LocalView_p2_b03_00_000f8080_tmp *object_ptr;
  object_ptr = (void *) GT_LOAD_FN(Vcall_000f8080_1, GT_LOAD_P(Vtable_000f8080_object, object->ptr_0)->ptr_34)(object);
  if (object_ptr != 0)
  {
    if (GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f8080_1, object_ptr->ptr_4)->s32_2c != 0)
    {
      return 0;
    }
    object_ptr = FUN_91c7_00102398(((void *) object_ptr) + 0x34);
    if (object_ptr != 0)
    {
      return 1;
    }
  }
  return 0;
}
