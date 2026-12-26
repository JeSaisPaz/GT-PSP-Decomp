/* GT PSP EBOOT 0x001b5c7c - leaf helper */
#include "p2_b06_01.h"
void *gen_p2_b06_01_001b5c7c(u32 value)
{
  LocalView_p2_b06_01_001b5c7c_tmp *object_ptr;
  object_ptr = FUN_003fa5f4();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001b8c58(value);
  }
  return object_ptr;
}
