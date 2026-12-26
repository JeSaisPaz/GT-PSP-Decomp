/* GT PSP EBOOT 0x001802d4 - leaf helper */
#include "p2_b06_00.h"
void *gen_p2_b06_00_001802d4(u32 value)
{
  LocalView_p2_b06_00_001802d4_tmp *object_ptr;
  object_ptr = FUN_003eb7e8();
  if (object_ptr->s32_14 == 0)
  {
    return thunk_FUN_003ea9bc(value);
  }
  return object_ptr;
}
