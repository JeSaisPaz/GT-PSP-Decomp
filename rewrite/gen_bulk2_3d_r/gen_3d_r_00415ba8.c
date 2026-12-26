/* GT PSP EBOOT 0x00415ba8 - leaf helper */
#include "gen_bulk2_3d_r.h"

void gen_3d_r_00415ba8(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_00220b9c(value2);
  gen_callee3_00360654(value2);
  return;
}
