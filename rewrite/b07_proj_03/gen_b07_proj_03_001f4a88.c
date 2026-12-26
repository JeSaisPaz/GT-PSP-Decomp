/* GT PSP EBOOT 0x001f4a88 - leaf helper */
#include "b07_proj_03.h"
void *gen_b07_proj_03_001f4a88(u32 value)
{
  LocalView_b07_proj_03_001f4a88_tmp *object_ptr;
  object_ptr = FUN_00408820();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001d4eb8(value);
  }
  return object_ptr;
}
