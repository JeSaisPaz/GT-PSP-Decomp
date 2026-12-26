/* GT PSP EBOOT 0x001fe7c8 - leaf helper */
#include "b07_proj_04.h"
void *gen_b07_proj_04_001fe7c8(u32 value)
{
  LocalView_b07_proj_04_001fe7c8_tmp *object_ptr;
  object_ptr = FUN_0040baf0();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_00167a38(value);
  }
  return object_ptr;
}
