/* GT PSP EBOOT 0x00204ef8 - leaf helper */
#include "p2_b08_00.h"
void *gen_p2_b08_00_00204ef8(u32 value)
{
  LocalView_p2_b08_00_00204ef8_tmp *object_ptr;
  object_ptr = FUN_0040eff8();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_00167a38(value);
  }
  return object_ptr;
}
