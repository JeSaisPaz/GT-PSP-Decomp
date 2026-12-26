/* GT PSP EBOOT 0x001f0640 - leaf helper */
#include "b07_proj_03.h"
void *gen_b07_proj_03_001f0640(u32 value)
{
  LocalView_b07_proj_03_001f0640_tmp *object_ptr;
  object_ptr = FUN_00407478();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001deee4(value);
  }
  return object_ptr;
}
