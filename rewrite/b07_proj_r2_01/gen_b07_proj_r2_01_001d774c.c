/* GT PSP EBOOT 0x001d774c - leaf helper */
#include "b07_proj_r2_01.h"
void *gen_b07_proj_r2_01_001d774c(u32 value)
{
  LocalView_b07_proj_r2_01_001d774c_tmp *object_ptr;
  object_ptr = FUN_00403064();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_00167a38(value);
  }
  return object_ptr;
}
