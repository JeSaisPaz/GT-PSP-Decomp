/* GT PSP EBOOT 0x001f49e4 - leaf helper */
#include "b07_proj_03.h"
void *gen_b07_proj_03_001f49e4(u32 value)
{
  LocalView_b07_proj_03_001f49e4_tmp *object_ptr;
  object_ptr = FUN_004087a0();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001d3d14(value);
  }
  return object_ptr;
}
