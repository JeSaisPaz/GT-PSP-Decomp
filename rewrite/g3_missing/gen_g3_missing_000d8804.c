/* GT PSP EBOOT 0x000d8804 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_000d8804(Arg0Object_f40028 *value, s32 value2, u32 value3, u32 value4, u32 value5, u32 *object6)
{
  LocalView_g3_missing_000d8804_ptr *object_ptr;
  (void) value3;
  (void) value5;
  if (value2 == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000d8804_ptr, value->ptr_134);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_000d8804_1, GT_LOAD_P(Vtable_000d8804_ptr, object_ptr->ptr_0)->ptr_c0)(object_ptr, *object6, value4, value5);
      return;
    }
  }
  else
    if (value2 == 1)
  {
    FUN_000d6964(value, value4);
    return;
  }
  return;
}
