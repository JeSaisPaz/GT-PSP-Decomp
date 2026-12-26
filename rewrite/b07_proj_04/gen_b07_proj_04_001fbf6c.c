/* GT PSP EBOOT 0x001fbf6c - leaf helper */
#include "b07_proj_04.h"
void *gen_b07_proj_04_001fbf6c(u32 value)
{
  LocalView_b07_proj_04_001fbf6c_tmp *object_ptr;
  object_ptr = FUN_0040b084();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_0020c154(value);
  }
  return object_ptr;
}
