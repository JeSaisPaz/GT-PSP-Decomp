/* GT PSP EBOOT 0x001e2758 - leaf helper */
#include "b07_proj_r2_02.h"
void *gen_b07_proj_r2_02_001e2758(u32 value)
{
  LocalView_b07_proj_r2_02_001e2758_tmp *object_ptr;
  object_ptr = FUN_004058cc();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_00197180(value);
  }
  return object_ptr;
}
