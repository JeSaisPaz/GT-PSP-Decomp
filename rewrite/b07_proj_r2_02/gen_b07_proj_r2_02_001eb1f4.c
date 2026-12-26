/* GT PSP EBOOT 0x001eb1f4 - leaf helper */
#include "b07_proj_r2_02.h"
void *gen_b07_proj_r2_02_001eb1f4(u32 value)
{
  LocalView_b07_proj_r2_02_001eb1f4_tmp *object_ptr;
  object_ptr = FUN_004072d8();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001deee4(value);
  }
  return object_ptr;
}
