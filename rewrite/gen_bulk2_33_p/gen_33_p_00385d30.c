/* GT PSP EBOOT 0x00385d30 - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_00385d30(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_00013988(value2);
  gen_callee_00385cf0(value2 + 4);
  gen_callee2_00360654(value2);
  return;
}
