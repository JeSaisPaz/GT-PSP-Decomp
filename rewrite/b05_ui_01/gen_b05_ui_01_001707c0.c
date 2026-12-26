/* GT PSP EBOOT 0x001707c0 - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_001707c0(void *value, Arg1Object_682b06 *object2)
{
  u32 result;
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if (aux_ptr != 0)
  {
    result = thunk_FUN_001702a4();
    aux_ptr = FUN_00272f20(aux_ptr, result);
    if (aux_ptr != 0)
    {
      FUN_00257ad8(value, object2->s32_0);
      return 1;
    }
  }
  return 0;
}
