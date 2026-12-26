/* GT PSP EBOOT 0x001fb394 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fb394(Arg0Object_b43222 *value)
{
  s32 word;
  LocalView_b07_proj_04_001fb394_ptr *object_ptr;
  FUN_001b71e8(value);
  object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fb394_ptr, value->ptr_84);
  if (object_ptr != 0)
  {
    (void) word;
    while (1)
    {
      GT_LOAD_FN(Vcall_001fb394_1, GT_LOAD_P(Vtable_001fb394_ptr, object_ptr->ptr_0)->ptr_12c)(object_ptr);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001fb394_ptr, object_ptr->ptr_54);
      if (object_ptr == 0)
        break;
      (void) word;
    }

  }
  return;
}
