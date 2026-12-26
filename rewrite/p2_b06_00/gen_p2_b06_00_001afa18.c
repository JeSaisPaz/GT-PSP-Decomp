/* GT PSP EBOOT 0x001afa18 - leaf helper */
#include "p2_b06_00.h"
void *gen_p2_b06_00_001afa18(u32 value)
{
  LocalView_p2_b06_00_001afa18_tmp *object_ptr;
  object_ptr = FUN_003f9278();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001fe7c8(value);
  }
  return object_ptr;
}
