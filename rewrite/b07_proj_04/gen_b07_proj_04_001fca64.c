/* GT PSP EBOOT 0x001fca64 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fca64(Arg0Object_b034af *value)
{
  s32 word;
  LocalView_b07_proj_04_001fca64_ptr *object_ptr;
  FUN_00166540(value);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fca64_ptr, value->ptr_f4);
  if (object_ptr != 0)
  {
    (void) word;
    while (1)
    {
      GT_LOAD_FN(Vcall_001fca64_1, GT_LOAD_P(Vtable_001fca64_ptr, object_ptr->ptr_0)->ptr_12c)(object_ptr);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fca64_ptr, object_ptr->ptr_54);
      if (object_ptr == 0)
        break;
      (void) word;
    }

  }
  return;
}
