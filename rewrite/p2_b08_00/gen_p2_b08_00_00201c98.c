/* GT PSP EBOOT 0x00201c98 - leaf helper */
#include "p2_b08_00.h"
void *gen_p2_b08_00_00201c98(u32 value)
{
  LocalView_p2_b08_00_00201c98_tmp *object_ptr;
  object_ptr = FUN_0040ce60();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001d4eb8(value);
  }
  return object_ptr;
}
