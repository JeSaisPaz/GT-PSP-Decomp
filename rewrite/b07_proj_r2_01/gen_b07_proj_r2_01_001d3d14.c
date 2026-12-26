/* GT PSP EBOOT 0x001d3d14 - leaf helper */
#include "b07_proj_r2_01.h"
void *gen_b07_proj_r2_01_001d3d14(u32 value)
{
  LocalView_b07_proj_r2_01_001d3d14_tmp *object_ptr;
  object_ptr = FUN_004004bc();
  if (object_ptr->s32_14 == 0)
  {
    return thunk_FUN_003ea9bc(value);
  }
  return object_ptr;
}
