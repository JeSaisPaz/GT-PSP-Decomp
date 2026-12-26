/* GT PSP EBOOT 0x00384f00 - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_00384f00(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_00007ef8(value2);
  gen_callee2_00360654(value2);
  return;
}
