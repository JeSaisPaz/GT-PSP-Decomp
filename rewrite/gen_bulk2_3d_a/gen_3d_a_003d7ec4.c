/* GT PSP EBOOT 0x003d7ec4 - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d7ec4(u32 value, s32 value2)
{
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_0010f570(value2);
  gen_callee3_00360654(value2);
  return;
}
