/* GT PSP EBOOT 0x00179a38 - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_00179a38(void *value, Arg1Object_682b06 *object2)
{
  u32 result;
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if (aux_ptr != 0)
  {
    result = thunk_FUN_001796c0();
    aux_ptr = FUN_00272f20(aux_ptr, result);
    if (aux_ptr != 0)
    {
      FUN_56a5_00257ad8(value, object2->s32_0);
      return 1;
    }
  }
  return 0;
}
