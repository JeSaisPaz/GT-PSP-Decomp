/* GT PSP EBOOT 0x002d58f0 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d58f0(s32 value, GenFp_002d58f0_object2 object2, u32 value3, u32 value4)
{
  u32 result;
  if ((value == 0) && ((result = gen_callee_d84dc5_002dc968(value3), (result & 1) != 0)))
  {
    (*object2)(value3, value4);
  }
  return;
}
