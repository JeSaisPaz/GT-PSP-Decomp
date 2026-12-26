/* GT PSP EBOOT 0x00215ee4 - leaf helper */
#include "p2r2_b08_00.h"
void *gen_p2r2_b08_00_00215ee4(u32 value)
{
  LocalView_p2r2_b08_00_00215ee4_tmp *object_ptr;
  object_ptr = FUN_00414ecc();
  if (object_ptr->s32_14 == 0)
  {
    return thunk_FUN_003ea9bc(value);
  }
  return object_ptr;
}
