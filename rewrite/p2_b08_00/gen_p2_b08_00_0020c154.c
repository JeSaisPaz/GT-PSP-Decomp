/* GT PSP EBOOT 0x0020c154 - leaf helper */
#include "p2_b08_00.h"
void *gen_p2_b08_00_0020c154(u32 value)
{
  LocalView_p2_b08_00_0020c154_tmp *object_ptr;
  object_ptr = FUN_004109ac();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_001b8c58(value);
  }
  return object_ptr;
}
