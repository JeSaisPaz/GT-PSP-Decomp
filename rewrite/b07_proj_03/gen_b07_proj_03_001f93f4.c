/* GT PSP EBOOT 0x001f93f4 - leaf helper */
#include "b07_proj_03.h"
void *gen_b07_proj_03_001f93f4(u32 value)
{
  LocalView_b07_proj_03_001f93f4_tmp *object_ptr;
  object_ptr = FUN_0040acfc();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001b8c58(value);
  }
  return object_ptr;
}
