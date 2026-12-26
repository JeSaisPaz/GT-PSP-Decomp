/* GT PSP EBOOT 0x0034489c - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_0034489c(u32 value, s32 value2, void *value3)
{
  u32 result;
  (void) value;
  if (value2 == 0)
  {
    return 0;
  }
  result = gen_callee_00344848(value2, value3);
  return result;
}
