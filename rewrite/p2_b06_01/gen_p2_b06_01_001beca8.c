/* GT PSP EBOOT 0x001beca8 - leaf helper */
#include "p2_b06_01.h"
void *gen_p2_b06_01_001beca8(u32 value)
{
  LocalView_p2_b06_01_001beca8_tmp *object_ptr;
  object_ptr = FUN_003fc754();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_0020c154(value);
  }
  return object_ptr;
}
