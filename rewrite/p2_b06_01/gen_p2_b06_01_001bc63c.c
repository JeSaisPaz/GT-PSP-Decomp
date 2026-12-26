/* GT PSP EBOOT 0x001bc63c - leaf helper */
#include "p2_b06_01.h"
void *gen_p2_b06_01_001bc63c(u32 value)
{
  LocalView_p2_b06_01_001bc63c_tmp *object_ptr;
  object_ptr = FUN_003fbce4();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001deee4(value);
  }
  return object_ptr;
}
