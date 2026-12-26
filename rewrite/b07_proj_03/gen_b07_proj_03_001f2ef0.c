/* GT PSP EBOOT 0x001f2ef0 - leaf helper */
#include "b07_proj_03.h"
void *gen_b07_proj_03_001f2ef0(u32 value)
{
  LocalView_b07_proj_03_001f2ef0_tmp *object_ptr;
  object_ptr = FUN_00408010();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_0020c154(value);
  }
  return object_ptr;
}
