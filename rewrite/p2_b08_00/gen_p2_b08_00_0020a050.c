/* GT PSP EBOOT 0x0020a050 - leaf helper */
#include "p2_b08_00.h"
void *gen_p2_b08_00_0020a050(u32 value)
{
  LocalView_p2_b08_00_0020a050_tmp *object_ptr;
  object_ptr = FUN_00410764();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001fe7c8(value);
  }
  return object_ptr;
}
