/* GT PSP EBOOT 0x001c70c0 - leaf helper */
#include "b07_proj_r2_00.h"
void *gen_b07_proj_r2_00_001c70c0(u32 value)
{
  LocalView_b07_proj_r2_00_001c70c0_tmp *object_ptr;
  object_ptr = FUN_003fe1d0();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_0020a050(value);
  }
  return object_ptr;
}
