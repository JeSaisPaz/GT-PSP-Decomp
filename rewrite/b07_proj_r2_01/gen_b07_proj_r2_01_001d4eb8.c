/* GT PSP EBOOT 0x001d4eb8 - leaf helper */
#include "b07_proj_r2_01.h"
void *gen_b07_proj_r2_01_001d4eb8(u32 value)
{
  LocalView_b07_proj_r2_01_001d4eb8_tmp *object_ptr;
  object_ptr = FUN_00400f64();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_0020c154(value);
  }
  return object_ptr;
}
