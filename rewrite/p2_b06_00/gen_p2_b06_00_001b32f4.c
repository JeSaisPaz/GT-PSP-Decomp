/* GT PSP EBOOT 0x001b32f4 - leaf helper */
#include "p2_b06_00.h"
void *gen_p2_b06_00_001b32f4(u32 value)
{
  LocalView_p2_b06_00_001b32f4_tmp *object_ptr;
  object_ptr = FUN_003fa51c();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_0020a050(value);
  }
  return object_ptr;
}
