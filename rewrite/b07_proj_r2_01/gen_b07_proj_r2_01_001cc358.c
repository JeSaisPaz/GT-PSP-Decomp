/* GT PSP EBOOT 0x001cc358 - leaf helper */
#include "b07_proj_r2_01.h"
void *gen_b07_proj_r2_01_001cc358(u32 value)
{
  LocalView_b07_proj_r2_01_001cc358_tmp *object_ptr;
  object_ptr = FUN_003ff524();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001919d4(value);
  }
  return object_ptr;
}
