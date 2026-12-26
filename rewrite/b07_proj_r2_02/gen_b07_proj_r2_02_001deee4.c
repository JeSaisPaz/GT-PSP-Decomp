/* GT PSP EBOOT 0x001deee4 - leaf helper */
#include "b07_proj_r2_02.h"
void *gen_b07_proj_r2_02_001deee4(u32 value)
{
  LocalView_b07_proj_r2_02_001deee4_tmp *object_ptr;
  object_ptr = FUN_0040519c();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_00204ef8(value);
  }
  return object_ptr;
}
