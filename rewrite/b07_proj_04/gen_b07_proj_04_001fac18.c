/* GT PSP EBOOT 0x001fac18 - leaf helper */
#include "b07_proj_04.h"
void *gen_b07_proj_04_001fac18(u32 value)
{
  LocalView_b07_proj_04_001fac18_tmp *object_ptr;
  object_ptr = FUN_0040aea8();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_0020a050(value);
  }
  return object_ptr;
}
