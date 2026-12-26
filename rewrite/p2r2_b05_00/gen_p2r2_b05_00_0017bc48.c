/* GT PSP EBOOT 0x0017bc48 - leaf helper */
#include "p2r2_b05_00.h"
void *gen_p2r2_b05_00_0017bc48(u32 value)
{
  LocalView_p2r2_b05_00_0017bc48_tmp *object_ptr;
  object_ptr = FUN_003eafa0();
  if (object_ptr->s32_14 == 0)
  {
    return FUN_00167a38(value);
  }
  return object_ptr;
}
